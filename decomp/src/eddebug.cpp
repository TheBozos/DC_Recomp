// The town editor's debug print and debug camera (EdD...): a debug font's text (AddStr, EdDPrint, EdDPrintVector),
// drawn each frame with a frame count (EdDDrawFont), written out (EdOutPutFile), and the pad-driven camera
// (EdDMoveCamera, EdDMoveCameraRef). What they keep in globals (the debug flag, the font, the frame count and its
// first-call byte) left guest RAM for the native world (world.h: edDebug...); these are its only readers and writers.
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
        constexpr uint32_t kSprintf = 0x105058, kStrlen = 0x105680, kStrcpy = 0x105568, kEdDPrint = 0x170510,
                           kAddStr = 0x1703d0, kOpen = 0x117e18, kWrite = 0x118460, kClose = 0x117fd8,
                           kFptodp = 0x111240;
        constexpr uint32_t kSub = 0x1217b8, kAdd = 0x1217a0, kScale = 0x1217e8, kSqrtf = 0x11de68, kAtan2f = 0x11dd40,
                           kCosf = 0x11d6b0, kSinf = 0x11d8a0, kPad = 0x1cbc540, kStickX = 0x12b710,
                           kStickY = 0x12b6d0, kStickZ = 0x12b750, kButton = 0x12b810, kGetProjection = 0x12d990,
                           kSetProjection = 0x12d960, kFrameCtor = 0x12a1c0, kSetFramePos = 0x127ee0,
                           kDrawBound = 0x170fa0;
        constexpr uint32_t kSpeed = 0x2a1a14; // gp - 0x7DDC, .sdata: the camera's sideways speed
        constexpr uint32_t kSign = 0x80000000;
        constexpr std::initializer_list<Call::Save> kCameraSaves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }

        // a0 the pad (0x1CBC540), as the original makes it (v0 0x1CC0000 first).
        void pad(const Call &call)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
        }

        void saveFloats(const Call &call)
        {
            for (uint32_t i = 0; i < 5; ++i)
                word(call, call.sp() + i * 4) = call.ctx->fu[20 + i];
        }
        void restoreFloats(const Call &call)
        {
            for (uint32_t i = 0; i < 5; ++i)
                call.ctx->fu[20 + i] = word(call, call.sp() + i * 4);
        }

        // The camera's distance (f20, from the offset at sp + 0x60) is the caller's; this is its step: sp + 0x70
        // the move (x f22 cos + f24 sin, y f23, z f24 cos - f22 sin of the angle f21).
        void move(const Call &call, int part)
        {
            auto &f = call.ctx->fu;
            switch (part)
            {
            case 0: f[20] = bozo::fmul(call.ctx, f[22], f[0]); break;
            case 1:
                f[0] = bozo::fadd(call.ctx, f[20], bozo::fmul(call.ctx, f[24], f[0]));
                word(call, call.sp() + 0x70) = f[0];
                word(call, call.sp() + 0x74) = f[23];
                break;
            case 2: f[20] = bozo::fmul(call.ctx, f[24], f[0]); break;
            default:
                f[0] = bozo::fsub(call.ctx, f[20], bozo::fmul(call.ctx, f[22], f[0]));
                word(call, call.sp() + 0x78) = f[0];
                return;
            }
            f[12] = f[21];
        }

        // One corner (a0 its index) of the bound box drawn: each axis from the pair at sp + 0x2E8, w 1.
        void corner(const Call &call)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            for (uint32_t axis = 0; axis < 3; ++axis)
            {
                r[2].ud[0] = r[4].ud[0] & (1ull << axis);
                r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                f[0] = word(call, r[2].uw[0] + 0x2e8);
                if (axis == 0)
                {
                    r[2].ud[0] = sx(r[4].uw[0] << 4);
                    r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                }
                word(call, r[3].uw[0] + 0xb0 + axis * 4) = f[0];
            }
            r[2].ud[0] = 0x3f800000;
            word(call, r[3].uw[0] + 0xbc) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
    }

    // void EdDDebug(int): the debug print off.
    DC_FUNCTION(0x170250, "EdDDebug__Fi", void, EdDDebug, (int a0))
    {
        world().edDebugOn = 0;
    }

    // void EdDSetFont(CDebugFont *font).
    DC_FUNCTION(0x170260, "EdDSetFont__FP10CDebugFont", void, EdDSetFont, (int font))
    {
        world().edDebugFont = font;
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
        sprintf(int(frame + 0x10), int(0x29a268), edDebugFrame);
        EdDPrint(frame + 0x10);
        if (!w.edDebugOn)
        {
            Pointer<CDebugFont>(w.edDebugFont)->textLen = 0;
            return;
        }
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 31);
        CDebugFont_Draw(w.edDebugFont);
    }

    // void EdDCheck(): the font's text dropped past 500 characters.
    DC_FUNCTION(0x170320, "EdDCheck__Fv", void, EdDCheck, ())
    {
        World &w = world();
        Pointer<CDebugFont> edDebugFont(w.edDebugFont);
        if (!edDebugFont)
            return;
        int n = edDebugFont.address + 24;
        if (int(edDebugFont->textLen) < 501)
            return;
        Member(CDebugFont, textLen, uint32_t(n)) = 0;
    }

    // void EdOutPutFile(): with the debug print on and a font, its text written to a file (0x29A270, mode 0x602).
    DC_FUNCTION(0x170350, "EdOutPutFile__Fv", void, EdOutPutFile, ())
    {
        World &w = world();
        if (!w.edDebugOn)
            return;
        if (!w.edDebugFont)
            return;
        int sceOpen2 = sceOpen(int(0x29a270), 1538);
        if (sceOpen2 < 0)
            return;
        Pointer<CDebugFont> edDebugFont(w.edDebugFont);
        sceWrite(sceOpen2, edDebugFont.address + 28, edDebugFont->textLen);
        sceClose(sceOpen2);
    }

    // int AddStr(CDebugFont *font, char *s): s appended to the font's text (+ 0x1C, its length + 0x18); the
    // length added to the debug font's (as the original does, the global's, not the argument's). s's length.
    DC_FUNCTION(0x1703d0, "AddStr__FP10CDebugFontPc", int, AddStr, (int font, int s))
    {
        World &w = world();
        int strlen2 = strlen(s);
        strcpy(font + *Pointer<uint32_t>(font + 24) + 28, s);
        Pointer<CDebugFont> edDebugFont(w.edDebugFont);
        edDebugFont->textLen += strlen2;
        return strlen2;
    }

    // void EdDPrintVector(char *name, float *v): with the debug print on and a font, "name x y z" (0x29A280) added.
    DC_FUNCTION(0x170450, "EdDPrintVector__FPcPf", void, EdDPrintVector, (int name, int v))
    {
        Frame<0xd0> frame;
        World &w = world();
        if (!w.edDebugOn)
            return;
        if (!w.edDebugFont)
            return;
        int fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(v)));
        int fptodp3 = fptodp(asFloat(*Pointer<uint32_t>(v + 4)));
        sprintf(int(frame + 0x50), int(0x29a280), name, fptodp2, fptodp3, int(fptodp(asFloat(*Pointer<uint32_t>(v + 8)))));
        AddStr(w.edDebugFont, frame + 0x50);
    }

    // void EdDPrint(char *s): with the debug print on and a font, s added.
    DC_FUNCTION(0x170510, "EdDPrint__FPc", void, EdDPrint, (int s))
    {
        World &w = world();
        if (!w.edDebugOn)
            return;
        int edDebugFont = w.edDebugFont;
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
        if (world().edDebugOn)
        {
            sceVu0SubVector(frame + 0x60, ref, eye);
            Float x = asFloat(Pointer<FVector>(frame + 0x60)->x);
            int n = frame + 0x68;
            Float z = asFloat(Member(FVector, z, uint32_t(n)));
            Float sqrtf2 = sqrtf(x * x + z * z);
            Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, z, uint32_t(n))));
            Float f = -CGamePad_GetLXf(kPad);
            if (CGamePad_On(kPad, 8))
                f = asFloat(*Pointer<uint32_t>(kSpeed)) * sqrtf2;
            if (CGamePad_On(kPad, 4))
                f = asFloat(*Pointer<uint32_t>(kSpeed)) * -sqrtf2;
            Float f2 = -CGamePad_GetRYf(kPad);
            Float f3 = -CGamePad_GetLYf(kPad);
            Float f4 = f * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x70) = (f4 + f3 * sinf(atan2f2)).bits;
            *Pointer<uint32_t>(frame + 0x74) = f2.bits;
            Float f5 = f3 * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x78) = (f5 - f * sinf(atan2f2)).bits;
            if (CGamePad_On(kPad, 64))
            {
                int n2 = frame + 0x70;
                sceVu0ScaleVector(n2, n2, 3.0f);
            }
            sceVu0AddVector(eye, eye, frame + 0x70);
            if (CGamePad_On(kPad, 128) && !CGamePad_On(kPad, 12))
                sceVu0AddVector(ref, ref, frame + 0x70);
            Float mGGetProjection = MGGetProjection();
            if (CGamePad_On(kPad, 8192))
                mGGetProjection += 1.0f;
            if (CGamePad_On(kPad, 32768))
                mGGetProjection -= 1.0f;
            if (mGGetProjection < 100.0f)
                mGGetProjection = 100.0f;
            if (mGGetProjection > 2000.0f)
                mGGetProjection = 2000.0f;
            MGSetProjection(mGGetProjection);
            CFrame_construct(frame + 0x80);
            int n3 = frame + 0x2e8;
            *Pointer<uint64_t>(n3) = moveCameraSigns().signs;
            Float f6;
            for (int i = 0; turn(i < 8); i++)
            {
                for (uint32_t n4 = 0; n4 < 3; n4++)
                {
                    f6 = asFloat(*Pointer<uint32_t>((((uint64_t(i) & (1 << n4)) != 0) << 2) + (frame + 0) + 744));
                    if (!n4)
                        n3 = (i << 4) + (frame + 0);
                    *Pointer<uint32_t>(n3 + 176 + n4 * 4) = f6.bits;
                }
                *Pointer<uint32_t>(n3 + 188) = 0x3f800000;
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
        if (world().edDebugOn)
        {
            sceVu0SubVector(frame + 0x60, ref, eye);
            Float x = asFloat(Pointer<FVector>(frame + 0x60)->x);
            int n = frame + 0x68;
            Float z = asFloat(Member(FVector, z, uint32_t(n)));
            Float sqrtf2 = sqrtf(x * x + z * z);
            Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, z, uint32_t(n))));
            Float f = -CGamePad_GetLXf(kPad);
            if (CGamePad_On(kPad, 8))
                f = asFloat(*Pointer<uint32_t>(kSpeed)) * -sqrtf2;
            if (CGamePad_On(kPad, 4))
                f = asFloat(*Pointer<uint32_t>(kSpeed)) * sqrtf2;
            Float rYf = CGamePad_GetRYf(kPad);
            Float f2 = -CGamePad_GetLYf(kPad);
            Float f3 = f * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x70) = (f3 + f2 * sinf(atan2f2)).bits;
            *Pointer<uint32_t>(frame + 0x74) = rYf.bits;
            Float f4 = f2 * cosf(atan2f2);
            *Pointer<uint32_t>(frame + 0x78) = (f4 - f * sinf(atan2f2)).bits;
            sceVu0AddVector(ref, ref, frame + 0x70);
            if (CGamePad_On(kPad, 128) && !CGamePad_On(kPad, 12))
                sceVu0AddVector(eye, eye, frame + 0x70);
            CFrame_construct(frame + 0x80);
            int n2 = frame + 0x2e8;
            *Pointer<uint64_t>(n2) = moveCameraRefSigns().signs;
            Float f5;
            for (int i = 0; turn(i < 8); i++)
            {
                for (uint32_t n3 = 0; n3 < 3; n3++)
                {
                    f5 = asFloat(*Pointer<uint32_t>((((uint64_t(i) & (1 << n3)) != 0) << 2) + (frame + 0) + 744));
                    if (!n3)
                        n2 = (i << 4) + (frame + 0);
                    *Pointer<uint32_t>(n2 + 176 + n3 * 4) = f5.bits;
                }
                *Pointer<uint32_t>(n2 + 188) = 0x3f800000;
            }
            CFrame_SetPosition(frame + 0x80, ref);
            DrawBound(frame + 0x80);
        }
    }

    // CEditArea::Clear(): a leaf (no calls).
    DC_FUNCTION(0x16ffc0, "Clear__9CEditAreaFv", void, CEditArea_Clear, (Pointer<CEditArea> self))
    {
        int i = 0;
        Pointer<CEditArea> editArea;
        for (;;)
        {
            if (i >= int(self->width))
            {
                self->gridChanged = 1;
                self->gridRemakeFrames = 4;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < int(self->height)); i2++)
            {
                editArea = Pointer<CEditArea>(i2 * 28 + (i * 448 + self.address));
                editArea->cells[0].partsNo = -1;
                editArea->cells[0].alt = 0;
                editArea->cells[0].word08 = 0;
                editArea->cells[0].partsId = -1;
                editArea->cells[0].code = -1;
                editArea->cells[0].partsExtra = -1;
                editArea->cells[0].word18 = -1;
            }
            i++;
        }
    }

    // CEditArea::Initialize(): it calls CEditArea::SetOffset, CEditArea::SetSize, CEditArea::Clear.
    DC_FUNCTION(0x170060, "Initialize__9CEditAreaFv", void, CEditArea_Initialize, (Pointer<CEditArea> self))
    {
        CEditArea_SetOffset(self, 0.0f, 0.0f, 0.0f);
        CEditArea_SetSize(self, 16, 16, 1.0f, 1.0f);
        self->gridFrame = 0;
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
        self->gridFrame = a1;
    }

    // CEditArea::GetGridFrame(): a leaf (no calls).
    DC_FUNCTION(0x170120, "GetGridFrame__9CEditAreaFv", int, CEditArea_GetGridFrame, (Pointer<CEditArea> self))
    {
        return self->gridFrame;
    }

    // CEditArea::SetOffset(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x170130, "SetOffset__9CEditAreaFfff", void, CEditArea_SetOffset, (Pointer<CEditArea> self, Float a1, Float a2, Float a3))
    {
        self->offsetX = a1.bits;
        self->offsetY = a2.bits;
        self->offsetZ = a3.bits;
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
        return asFloat(self->unitSize);
    }

    // CEditArea::GetUnitAlt(): a leaf (no calls).
    DC_FUNCTION(0x170210, "GetUnitAlt__9CEditAreaFv", Float, CEditArea_GetUnitAlt, (Pointer<CEditArea> self))
    {
        return asFloat(self->unitAlt);
    }

    // EdDMoveChara(CCharacter *, CCamera *): it calls CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, atan2f,
    // CGamePad::GetLXf, CGamePad::GetRYf, CGamePad::GetLYf, CGamePad::On and others.
    DC_FUNCTION(0x170b70, "EdDMoveChara__FP10CCharacterP7CCamera", void, EdDMoveChara, (Pointer<CCharacter> a0, int a1))
    {
        Frame<0x330> frame;
        if (a0)
        {
            callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getPositionPtr, int(a0.address), int(frame + 0x60));
            callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getRotationPtr, int(a0.address), int(frame + 0x90));
            CCamera_GetPos(a1, frame + 0x70);
            CCamera_GetRef(a1, frame + 0x80);
            sceVu0SubVector(frame + 0xa0, frame + 0x80, frame + 0x70);
            Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0xa0)->x), asFloat(Member(FVector, z, frame + 0xa8)));
            Float f = 0.5f;
            Float f2 = -CGamePad_GetLXf(0x1cbc540);
            Float f3 = -CGamePad_GetRYf(0x1cbc540);
            Float f4 = -CGamePad_GetLYf(0x1cbc540);
            if (CGamePad_On(0x1cbc540, 8))
                Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) + asFloat(*Pointer<uint32_t>(0x2a1a94))).bits;
            if (CGamePad_On(0x1cbc540, 4))
                Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) + asFloat(*Pointer<uint32_t>(0x2a1a98))).bits;
            int n = frame + 0x94;
            Float y = asFloat(Member(FVector, y, uint32_t(n)));
            if (y > asFloat(*Pointer<uint32_t>(0x2a1918)))
                Member(FVector, y, uint32_t(n)) = (y - asFloat(*Pointer<uint32_t>(0x2a1a04))).bits;
            Float y2 = asFloat(Member(FVector, y, uint32_t(n)));
            if (y2 < asFloat(*Pointer<uint32_t>(0x2a1a9c)))
                Member(FVector, y, uint32_t(n)) = (y2 + asFloat(*Pointer<uint32_t>(0x2a1aa0))).bits;
            Float f5 = f2 * cosf(atan2f2);
            Pointer<FVector>(frame + 0xb0)->x = (f5 + f4 * sinf(atan2f2)).bits;
            Member(FVector, y, frame + 0xb4) = f3.bits;
            Float f6 = f4 * cosf(atan2f2);
            Member(FVector, z, frame + 0xb8) = (f6 - f2 * sinf(atan2f2)).bits;
            if (CGamePad_On(0x1cbc540, 128))
                f = 1.0f;
            int n2 = frame + 0xb0;
            Float f7 = f;
            sceVu0ScaleVector(n2, n2, f7);
            int n3 = frame + 0x60;
            int n4 = frame + 0xb0;
            sceVu0AddVector(n3, n3, n4);
            callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setPositionPtr, int(a0.address), int(frame + 0x60), n4, Float(f7));
            callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setRotationPtr, int(a0.address), int(frame + 0x90));
            if (CGamePad_Down(0x1cbc540, 16))
            {
                sceVu0CopyVector(frame + 0x80, frame + 0x60);
                Member(FVector, y, frame + 0x84) = (asFloat(Member(FVector, y, frame + 0x84)) + asFloat(*Pointer<uint32_t>(0x2a18c4)) * asFloat(a0->shopTalkScale)).bits;
                CCamera_SetRef(a1, frame + 0x80);
            }
            Float ambientAddR = asFloat(a0->ambientAddR);
            if (CGamePad_On(0x1cbc540, 2))
                ambientAddR += asFloat(*Pointer<uint32_t>(0x2a1870));
            if (CGamePad_On(0x1cbc540, 1))
                ambientAddR -= asFloat(*Pointer<uint32_t>(0x2a1870));
            if (ambientAddR != asFloat(a0->ambientAddR))
            {
                a0->ambientAddR = ambientAddR.bits;
                a0->ambientAddG = ambientAddR.bits;
                a0->ambientAddB = ambientAddR.bits;
            }
            CFrame_construct(frame + 0xc0);
            *Pointer<uint64_t>(frame + 0x320) = *Pointer<uint64_t>(0x2a1f38);
            *Pointer<uint64_t>(frame + 0x328) = *Pointer<uint64_t>(0x2a1f40);
            for (int i = 0; turn(i < 8); i++)
            {
                Pointer<EdDMoveCharaFrame> edDMoveCharaFrame((i << 4) + (frame + 0));
                edDMoveCharaFrame->corners[0].x = Pointer<EdDMoveCharaFrame>(frame + 0)->xzRange[i & 1];
                edDMoveCharaFrame->corners[0].y = Pointer<EdDMoveCharaFrame>(frame + 0)->yRange[(i & 2) != 0];
                edDMoveCharaFrame->corners[0].z = Pointer<EdDMoveCharaFrame>(frame + 0)->xzRange[(i & 4) != 0];
                edDMoveCharaFrame->corners[0].w = Float(1.0f).bits;
            }
            CFrame_SetPosition(frame + 0xc0, frame + 0x60);
            CFrame_SetRotation(frame + 0xc0, asFloat(Pointer<FVector>(frame + 0x90)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, frame + 0x98)));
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
        int n3 = frame + 0x90;
        DrawLine(frame + 0x80, n3, 128, 64, 64, 80);
        int n4 = frame + 0xd0;
        DrawLine(n3, n4, 128, 64, 64, 80);
        int n5 = frame + 0xc0;
        DrawLine(n4, n5, 128, 64, 64, 80);
        DrawLine(n5, frame + 0x80, 128, 64, 64, 80);
        int n6 = frame + 0xa0;
        int n7 = frame + 0xb0;
        DrawLine(n6, n7, 128, 64, 64, 80);
        int n8 = frame + 0xf0;
        DrawLine(n7, n8, 128, 64, 64, 80);
        int n9 = frame + 0xe0;
        DrawLine(n8, n9, 128, 64, 64, 80);
        DrawLine(n9, n6, 128, 64, 64, 80);
        DrawLine(frame + 0x80, n6, 128, 64, 64, 80);
        DrawLine(n5, n9, 128, 64, 64, 80);
        DrawLine(n4, n8, 128, 64, 64, 80);
        DrawLine(n3, n7, 128, 64, 64, 80);
    }

    // EdSetBgmVol(float): it calls EdCheckTime, SndGetDefaultBgmVol, fptosi, SndBgmCheck, SndSetBgmVol, SndBgmStop,
    // fptodp, _dpfgt and others.
    DC_FUNCTION(0x171480, "EdSetBgmVol__Ff", void, EdSetBgmVol, (Float a0))
    {
        Float f = 1.0f;
        if (EdCheckTime(a0, 4.0f, 11.0f))
            f = 0.0f;
        if (a0 >= 3.0f && a0 < 4.0f)
            f = 4.0f - a0;
        int fptosi2 = fptosi(f * Float(SndGetDefaultBgmVol()));
        if (fptosi2 < 2)
            f = 0.0f;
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
        if (!game_dpfgt(fptodp(f), 0))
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
        *Pointer<uint32_t>(frame + 0x9c) = 0x3f800000;
        int vif1Packet = GetVif1Packet();
        *Pointer<uint64_t>(frame + 0x88) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x88)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x88) &= -4081;
        Pointer<GsTestFields>(frame + 0x88)->alphaTest = (Pointer<GsTestFields>(frame + 0x88)->alphaTest & -15) | 2;
        int n = frame + 0x8a;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -7) | 2;
        *Pointer<uint64_t>(frame + 0x90) = *Pointer<uint64_t>(0x2a23e0);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(frame + 0x88));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(frame + 0x90));
        sceVif1PkAddGsAD(vif1Packet, 0, 321);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x9c)) << 32) | ((uint64_t(a5 & 255) << 24) | ((uint64_t(a4 & 255) << 16) | (uint64_t(a2 & 255) | (uint64_t(a3 & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(int(a0->z)) << 32) | (uint64_t(int(a0->x)) | (uint64_t(int(a0->y)) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(int(a1->z)) << 32) | (uint64_t(int(a1->x)) | (uint64_t(int(a1->y)) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x171210);
}
