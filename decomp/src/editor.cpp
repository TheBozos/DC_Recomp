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
    DC_FUNCTION(0x166bb0, "CheckEditEffect__FP16EDIT_EFFECT_INFOf", int, CheckEditEffect, (Pointer<EditEffectInfo> info, Float now))
    {
        if (info->kind > 0)
        {
            int mapFlag = info->mapFlag;
            if (mapFlag <= 0 || !EdGetMapFlag(mapFlag))
            {
                uint32_t hourFrom = info->hourFrom.bits;
                uint32_t hourTo = info->hourTo.bits;
                if ((Float::raw(hourFrom) <= Float::raw(hourTo) || Float::raw(hourFrom) <= now || Float::raw(hourTo) > now) && (Float::raw(hourFrom) >= Float::raw(hourTo) || (Float::raw(hourFrom) <= now && Float::raw(hourTo) > now)))
                {
                    Pointer<CFrame> frame2 = info->frame;
                    if (!frame2)
                        return 1;
                    if (frame2->attr.drawFlags & 1)
                    {
                        for (Pointer<CFrame> parent = frame2->parent; turn(parent); parent = parent->parent)
                        {
                            if (!(*AddressOf(parent, attr).as<int16_t>() & 1))
                                return 0;
                        }
                        return 1;
                    }
                }
            }
        }
        return 0;
    }

    // InitEditEffect(CFrame *, EDIT_EFFECT_INFO *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x166970, "InitEditEffect__FP6CFrameP16EDIT_EFFECT_INFO", void, InitEditEffect, (Pointer<CFrame> frame2, Pointer<EditEffectInfo> editEffectInfo))
    {
        if (!frame2)
        {
            editEffectInfo->frame = nullptr;
            return;
        }
        editEffectInfo->frame = CFrame_SearchFrame(frame2, editEffectInfo);
        if (editEffectInfo->frame)
            return;
        editEffectInfo->frame = frame2;
    }

    // InitEditEffect(CFrame *, EPARTS_FUNC_DATA *, EDIT_EFFECT_INFO *): it calls strcpy, ConvertTime, InitEditEffect.
    DC_FUNCTION(0x1669d0, "InitEditEffect__FP6CFrameP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFO", int, InitEditEffect2, (Pointer<CFrame> frame2, Pointer<EditPartFunction> editPartFunction, Pointer<EditEffectInfo> editEffectInfo))
    {
        switch (int(editPartFunction->kind))
        {
        case 3:
            editEffectInfo->kind = 1;
            break;
        case 4:
            editEffectInfo->kind = 4;
            break;
        case 5:
        case 13:
            editEffectInfo->kind = 3;
            break;
        case 12:
            editEffectInfo->kind = 2;
            break;
        case 14:
            editEffectInfo->kind = 5;
            break;
        case 15:
            editEffectInfo->kind = 6;
            break;
        case 21:
            editEffectInfo->kind = 7;
            break;
        default:
            return 0;
        }
        editEffectInfo->mapFlag = editPartFunction->mapFlag;
        if (editPartFunction->frameName)
            strcpy(editEffectInfo, AddressOf(editPartFunction, frameName));
        else
            strcpy(editEffectInfo, AddressOf(frame2, name));
        editEffectInfo->hourFrom = ConvertTime(editPartFunction->hourFrom);
        editEffectInfo->hourTo = ConvertTime(editPartFunction->hourTo);
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                editEffectInfo->posW = 0x3f800000;
                InitEditEffect(frame2, editEffectInfo);
                return 1;
            }
            loopTurned();
            *AddressOf(editEffectInfo, gap024[i * 4 + 12]).as<uint32_t>() = *Pointer<uint32_t>(i * 4 + editPartFunction.address + 64);
            *Pointer<uint32_t>(i * 4 + editEffectInfo.address + 64) = *Pointer<uint32_t>(i * 4 + editPartFunction.address + 80);
            *Pointer<uint32_t>(i * 4 + editEffectInfo.address + 80) = *Pointer<uint32_t>(i * 4 + editPartFunction.address + 96);
            *Pointer<uint32_t>(i * 4 + editEffectInfo.address + 96) = *Pointer<uint32_t>(i * 4 + editPartFunction.address + 112);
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
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29a158 /* "lightling" */, -1);
        CFireOmni_SetTexture(Fire, texture, CTextureManager_GetTexture2(TexManager, 0x29a168 /* "blender" */, -1));
    }

    // EditEffectStep2(): it calls CFireOmni::FireCreate.
    DC_FUNCTION(0x166de0, "EditEffectStep2__Fv", void, EditEffectStep2, ())
    {
        CFireOmni_FireCreate(Fire);
    }

    // EdMenuLoop(ClsMes *): it calls ClsMes::Step, CGamePad::Down, ClsMes::State, ClsMes::InitMesWinTbl,
    // ClsMes::GoNextPage.
    DC_FUNCTION(0x173f00, "EdMenuLoop__FP6ClsMes", int, EdMenuLoop, (Pointer<ClsMes> clsMes))
    {
        if (!clsMes)
            return 1;
        ClsMes_Step(clsMes);
        if (CGamePad_Down(GamePad, 96))
        {
            if (ClsMes_State(clsMes) == 3)
            {
                clsMes->textSpeed = clsMes->textSpeedNormal;
                clsMes->mesId = -1;
                clsMes->fadeIn = 0;
                clsMes->cols = 70;
                clsMes->rows = 10;
                clsMes->lineCount = 0;
                clsMes->textWidthPx = 0;
                clsMes->textHeightPx = 0;
                clsMes->fade = 0.0f;
                clsMes->fadeIn = 1;
                clsMes->textSpeed = clsMes->textSpeedNormal;
                clsMes->pageEnd = 0;
                clsMes->shownChars = 0.0f;
                clsMes->entriesDone = 0;
                clsMes->pageStart = 0;
                clsMes->pageLast = 0;
                ClsMes_InitMesWinTbl(clsMes);
                clsMes->clutDefault = clsMes->clutNow;
                clsMes->waitFrames = 0;
                clsMes->pageFrames = 0;
                clsMes->pageAutoFrames = 0;
                clsMes->mesId = -1;
                clsMes->alpha = 128;
                for (int i = 0; turn(i < 10); i++)
                    clsMes->textVars[i] = -1;
                for (int number = 0; turn(number < 8); number++)
                    clsMes->numbers[number] = 0;
                clsMes->number = 0;
                clsMes->numberSigned = 0;
                clsMes->numberZero = 1;
                clsMes->numberNarrow = 0;
                clsMes->extraW = -1;
                clsMes->extraH = -1;
                clsMes->cursorLine = -1;
                clsMes->cursorY = 0;
                clsMes->cursorOnly = 0;
                for (int line = 0; turn(line < 10); line++)
                {
                    clsMes->lines[line].x = -1;
                    clsMes->lines[line].y = -1;
                }
                return 1;
            }
            if (ClsMes_State(clsMes) == 5)
                ClsMes_GoNextPage(clsMes);
            else
                clsMes->textSpeed = 0.0f;
        }
        return 0;
    }
}
