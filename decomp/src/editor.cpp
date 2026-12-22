// The town editor's frame image (EdSaveFrameImage*): the picture of the town the editor keeps (a CTexture at
// 0x1D19AA0) and its flag "waiting to be saved", which left guest RAM for the native world (world.h: saveFrameImage).
// Every routine that reads or writes the flag is here, each one resumable at its labels (DC_RESUMES), so no original
// code runs on after a stop inside them and reads the flag's old guest word.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    { // inside it: what the save routine is given

    }

    // void EdSaveFrameImage(CTexture texture): the texture (passed by value: a0 is the caller's copy) copied to a
    // stack copy of its own (doublewords, 5 times 16 bytes), the flag set, the copy then stored as the frame image
    // (quadwords). The registers move as the original's: a0/a2/a3 the first loop's source, count and destination (a1,
    // v1 the doublewords); a2/a0/a1 the second's source, count and destination (v1 the quadword).
    DC_FUNCTION(0x173e00, "EdSaveFrameImage__F8CTexture", void, EdSaveFrameImage, (Address texture))
    {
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
    }

    // void EdSaveFrameImageTask(): each frame, while the flag is set, the frame image is saved (0x12F970, guest
    // code, given the image's +0x28 and three zero quadwords) and re-initialized (CTexture::Initialize), the flag then
    // cleared. v1 keeps the flag as read.
    DC_FUNCTION(0x173e70, "EdSaveFrameImageTask__Fv", void, EdSaveFrameImageTask, ())
    {
        World &w = world();
        if (!w.saveFrameImage)
            return;
        MGMoveFrameBuffImage(AddressOf(frame_image_tex, tex0), 0, 0, 0);
        CTexture_Initialize(frame_image_tex);
        w.saveFrameImage = 0;
    }

    // void EdSaveFrameImageInit(): the frame image initialized (CTexture::Initialize), nothing waiting.
    DC_FUNCTION(0x173ed0, "EdSaveFrameImageInit__Fv", void, EdSaveFrameImageInit, ())
    {
        CTexture_Initialize(frame_image_tex);
        world().saveFrameImage = 0;
    }

    // int CheckEditEffect(EDIT_EFFECT_INFO *info, float now): whether an editor effect shows: on (+ 0x10 > 0), its map
    // flag (+ 0x14, when > 0) not set, the hour inside its window (+ 0x18 to + 0x1C, which may wrap past midnight),
    // and its frame (+ 0x20, when there) and every parent (+ 0x110) on (+ 0xB0 bit 0). 1, or v0 cleared whole. s0
    // info, f20 now; v1 walks the frames, its loop's head 0x166CC8.
    DC_FUNCTION(0x166bb0, "CheckEditEffect__FP16EDIT_EFFECT_INFOf", int, CheckEditEffect, (int info, Float now))
    {
        if (int(*Pointer<uint32_t>(info + 16)) > 0)
        {
            int n = *Pointer<uint32_t>(info + 20);
            if (n <= 0 || !EdGetMapFlag(n))
            {
                uint32_t n2 = *Pointer<uint32_t>(info + 24);
                uint32_t n3 = *Pointer<uint32_t>(info + 28);
                if ((Float::raw(n2) <= Float::raw(n3) || Float::raw(n2) <= now || Float::raw(n3) > now) && (Float::raw(n2) >= Float::raw(n3) || (Float::raw(n2) <= now && Float::raw(n3) > now)))
                {
                    int n4 = *Pointer<uint32_t>(info + 32);
                    if (n4)
                    {
                        if (!(*Pointer<int16_t>(n4 + 176) & 1))
                            return 0;
                        for (int n5 = *Pointer<uint32_t>(n4 + 272); turn(n5); n5 = *Pointer<uint32_t>(n5 + 272))
                        {
                            if (!(*Pointer<int16_t>(n5 + 176) & 1))
                                return 0;
                        }
                    }
                    return 1;
                }
            }
        }
        return 0;
    }

    // InitEditEffect(CFrame *, EDIT_EFFECT_INFO *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x166970, "InitEditEffect__FP6CFrameP16EDIT_EFFECT_INFO", void, InitEditEffect, (int a0, Pointer<EditEffectInfo> a1))
    {
        if (!a0)
        {
            a1->frame = 0;
            return;
        }
        a1->frame = CFrame_SearchFrame(a0, a1);
        if (a1->frame)
            return;
        a1->frame = a0;
    }

    // InitEditEffect(CFrame *, EPARTS_FUNC_DATA *, EDIT_EFFECT_INFO *): it calls strcpy, ConvertTime, InitEditEffect.
    DC_FUNCTION(0x1669d0, "InitEditEffect__FP6CFrameP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFO", int, InitEditEffect2, (int a0, Pointer<EditPartFunction> a1, Pointer<EditEffectInfo> a2))
    {
        int kind = a1->kind;
        if (kind != 21)
        {
            if (kind != 15)
            {
                if (kind != 14)
                {
                    if (kind != 4)
                    {
                        if (kind != 12)
                        {
                            if (kind != 13 && kind != 5)
                            {
                                if (kind != 3)
                                    return 0;
                                a2->kind = 1;
                            }
                            else
                                a2->kind = 3;
                        }
                        else
                            a2->kind = 2;
                    }
                    else
                        a2->kind = 4;
                }
                else
                    a2->kind = 5;
            }
            else
                a2->kind = 6;
        }
        else
            a2->kind = 7;
        a2->mapFlag = a1->mapFlag;
        if (a1->frameName)
            strcpy(a2.address, int(AddressOf(a1, frameName).address));
        else
            strcpy(a2.address, a0 + 280);
        a2->hourFrom = ConvertTime(a1->hourFrom);
        a2->hourTo = ConvertTime(a1->hourTo);
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                a2->posW = 0x3f800000;
                InitEditEffect(a0, a2);
                return 1;
            }
            loopTurned();
            *Pointer<uint32_t>(int(AddressOf(a2, gap024[i * 4 + 12]).address)) = *Pointer<uint32_t>(i * 4 + a1.address + 64);
            *Pointer<uint32_t>(i * 4 + a2.address + 64) = *Pointer<uint32_t>(i * 4 + a1.address + 80);
            *Pointer<uint32_t>(i * 4 + a2.address + 80) = *Pointer<uint32_t>(i * 4 + a1.address + 96);
            *Pointer<uint32_t>(i * 4 + a2.address + 96) = *Pointer<uint32_t>(i * 4 + a1.address + 112);
            i++;
        }
    }

    // EditEffectStep(): it calls CFireOmni::FireStep, CCandleEffect::Step, CTextureManager::GetTexture,
    // CCandleEffect::SetTexture, CFireOmni::SetTexture.
    DC_FUNCTION(0x166d10, "EditEffectStep__Fv", void, EditEffectStep, ())
    {
        CFireOmni_FireStep(Fire);
        CCandleEffect_Step(Candle);
        CCandleEffect_SetTexture(Candle, CTextureManager_GetTexture2(TexManager, 0x29a150 /* "rousoku" */, -1));
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29a158 /* "lightling" */, -1);
        CFireOmni_SetTexture(Fire, texture2, CTextureManager_GetTexture2(TexManager, 0x29a168 /* "blender" */, -1));
    }

    // EditEffectStep2(): it calls CFireOmni::FireCreate.
    DC_FUNCTION(0x166de0, "EditEffectStep2__Fv", void, EditEffectStep2, ())
    {
        CFireOmni_FireCreate(Fire);
    }

    // EdMenuLoop(ClsMes *): it calls ClsMes::Step, CGamePad::Down, ClsMes::State, ClsMes::InitMesWinTbl,
    // ClsMes::GoNextPage.
    DC_FUNCTION(0x173f00, "EdMenuLoop__FP6ClsMes", int, EdMenuLoop, (Pointer<ClsMes> a0))
    {
        if (!a0)
            return 1;
        ClsMes_Step(a0);
        if (CGamePad_Down(GamePad, 96))
        {
            if (ClsMes_State(a0) == 3)
            {
                a0->textSpeed = a0->textSpeedNormal;
                a0->mesId = -1;
                a0->fadeIn = 0;
                a0->cols = 70;
                a0->rows = 10;
                a0->lineCount = 0;
                a0->textWidthPx = 0;
                a0->textHeightPx = 0;
                a0->fade = 0.0f;
                a0->fadeIn = 1;
                a0->textSpeed = a0->textSpeedNormal;
                a0->pageEnd = 0;
                a0->shownChars = 0.0f;
                a0->entriesDone = 0;
                a0->pageStart = 0;
                a0->pageLast = 0;
                ClsMes_InitMesWinTbl(a0);
                a0->clutDefault = a0->clutNow;
                a0->waitFrames = 0;
                a0->pageFrames = 0;
                a0->pageAutoFrames = 0;
                a0->mesId = -1;
                a0->alpha = 128;
                for (int i = 0; turn(i < 10); i++)
                    a0->textVars[i] = -1;
                for (int i = 0; turn(i < 8); i++)
                    a0->numbers[i] = 0;
                a0->number = 0;
                a0->numberSigned = 0;
                a0->numberZero = 1;
                a0->numberNarrow = 0;
                a0->extraW = -1;
                a0->extraH = -1;
                a0->cursorLine = -1;
                a0->cursorY = 0;
                a0->cursorOnly = 0;
                for (int i = 0; turn(i < 10); i++)
                {
                    a0->lines[i].x = -1;
                    a0->lines[i].y = -1;
                }
                return 1;
            }
            if (ClsMes_State(a0) == 5)
                ClsMes_GoNextPage(a0);
            else
                a0->textSpeed = 0.0f;
        }
        return 0;
    }
}
