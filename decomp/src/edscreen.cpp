// The town editor's screen effects: its fade (a colour, 0x1D3D1C0: r, g, b, alpha as floats, drawn over the screen in
// 64x32 tiles) and the opened item box (two CFrameVu1s posed from a position and a rotation, opening over 40 frames).
// Their state left guest RAM for the native world (world.h: edFade..., itemBox...); every routine that reads or
// writes it is here, written register by register and resumable at each of its calls.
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

    namespace
    {
        constexpr uint32_t kFadeColour = 0x1d3d1c0;

    }

    // void EdFadeInit(): no fade, the colour cleared.
    DC_FUNCTION(0x1896d0, "EdFadeInit__Fv", void, EdFadeInit, ())
    {
        World &w = world();
        uint32_t n = 4;
        for (;;)
        {
            uint32_t n2 = n;
            n--;
            if (!n2)
            {
                w.edFadeDir = 0;
                w.edFadeStep = 0.0f;
                w.edFadeDone = 0;
                return;
            }
            *Pointer<uint32_t>(4 * n + kFadeColour) = 0;
        }
    }

    // void EdFadeIn(int frames, float r, float g, float b): from opaque (128) down. v1 as the original leaves it.
    DC_FUNCTION(0x189710, "EdFadeIn__Fifff", void, EdFadeIn, (int frames, Float r, Float g, Float b))
    {
        World &w = world();
        if (!w.edFadeDir || frames < 0)
            fadeColour().alpha = 128.0f;
        w.edFadeDir = 1;
        w.edFadeDone = 0;
        if (frames < 0)
            w.edFadeStep = 0.0f;
        else
            w.edFadeStep = 128.0f / Float(frames);
        fade_col->red = r;
        fade_col->green = g;
        fade_col->blue = b;
    }
    // void EdFadeOut(int frames, float r, float g, float b): from clear (0) up.
    DC_FUNCTION(0x189790, "EdFadeOut__Fifff", void, EdFadeOut, (int frames, Float r, Float g, Float b))
    {
        World &w = world();
        if (!w.edFadeDir || frames < 0)
            fadeColour().alpha = 0.0f;
        w.edFadeDir = -1;
        w.edFadeDone = 0;
        if (frames < 0)
            w.edFadeStep = 0.0f;
        else
            w.edFadeStep = 128.0f / Float(frames);
        fade_col->red = r;
        fade_col->green = g;
        fade_col->blue = b;
    }

    // int EdFadeOutCheck(): the fade has ended.
    DC_FUNCTION(0x189810, "EdFadeOutCheck__Fv", int, EdFadeOutCheck, ())
    {
        return world().edFadeDone;
    }

    // void EdFadeInOut(): a frame of the fade: the colour as bytes (fptosi each: s0..s3); a fade in (dir 1) steps the
    // alpha down to 0 and ends (dir 0), a fade out (-1) steps it up to 128 (dir stays); both mark it done. Then the
    // screen covered: 640x224 in 64x32 tiles (0x12FA70 with the rectangle at sp + 0x70: x, y, 0x400, 0x200 and the
    // colour). s4 x, s5 y.
    DC_FUNCTION(0x189860, "EdFadeInOut__Fv", void, EdFadeInOut, ())
    {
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
    }

    // The opened item box: frame (the box) posed at the position and rotation EdSetOpenItemBox copies, its "FUTA"
    // (lid, 0x29A310) swung open over the last 20 of 40 frames; frame2 drawn with the ambient raised while it opens.

    // void EdInitOpenItemBox(CFrameVu1 *box, CFrameVu1 *item): not open, the frames kept.
    DC_FUNCTION(0x173aa0, "EdInitOpenItemBox__FP9CFrameVu1P9CFrameVu1", void, EdInitOpenItemBox, (Pointer<CFrameVu1> box, Pointer<CFrameVu1> item))
    {
        World &w = world();
        w.itemBoxShut = 0;
        w.itemBoxOpening = 0;
        w.itemBoxFrames = 0;
        w.itemBoxFrame = box.as<CFrame>();
        w.itemBoxItem = item;
    }

    // void EdSetOpenItemBox(float *pos, float *rot): the box opens (40 frames) at pos, turned rot (both copied).
    // a2 pos, s0 rot.
    DC_FUNCTION(0x173ac0, "EdSetOpenItemBox__FPfPf", void, EdSetOpenItemBox, (Pointer<Float> pos, Pointer<Float> rot))
    {
        World &w = world();
        if (!w.itemBoxFrame)
            return;
        w.itemBoxOpening = 1;
        w.itemBoxShut = 0;
        w.itemBoxFrames = 40;
        sceVu0CopyVector(ibox_pos, pos);
        sceVu0CopyVector(ibox_rot, rot);
    }

    // void EdStepOpenItemBox(): a frame of the box: the count down (below 0: over); the box posed, its lid (SearchFrame
    // "FUTA", rotation type 2) turned: opening, -(c - c (n - 20) / 20) about x for the last 20 frames (c the
    // .sdata angle at gp - 0x7F38); shutting (never set), k * -(c (n - 5) / 5 ...) as the original. s0 the lid.
    DC_FUNCTION(0x173b30, "EdStepOpenItemBox__Fv", void, EdStepOpenItemBox, ())
    {
        World &w = world();
        if (!w.itemBoxOpening && !w.itemBoxShut)
            return;
        w.itemBoxFrames--;
        if (w.itemBoxFrames < 0)
        {
            w.itemBoxOpening = 0;
            w.itemBoxShut = 0;
            return;
        }
        Pointer<CFrame> itemBoxFrame = w.itemBoxFrame;
        if (!itemBoxFrame)
            return;
        CFrame_SetPosition(itemBoxFrame, ibox_pos);
        CFrame_SetRotation(w.itemBoxFrame, itemBoxRot().x, itemBoxRot().y, itemBoxRot().z);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(w.itemBoxFrame, 0x29a310 /* "top" */);
        CFrame_SetRotType(frame2, 2);
        Float x;
        if (w.itemBoxOpening)
        {
            int itemBoxFrames = w.itemBoxFrames;
            if (itemBoxFrames < 21)
                return;
            x = -(1.5707964f - 1.5707964f * Float(itemBoxFrames - 20) / 20.0f);
        }
        else
        {
            int itemBoxFrames = w.itemBoxFrames;
            Float f;
            if (itemBoxFrames >= 6)
                f = 1.5707964f - 1.5707964f * Float(itemBoxFrames - 5) / 5.0f;
            else
                f = 1.5707964f * Float(itemBoxFrames) / 5.0f;
            x = 0.2f * -f;
        }
        CFrame_SetRotation(frame2, x, 0.0f, 0.0f);
    }

    // void EdDrawOpenItemBox(): while the box opens: the box posed again, the ambient kept (MGGetAmbient to sp + 0x10,
    // copied to sp + 0x20), its alpha 128 n / 20 for the last 20 frames, set while opening; the item drawn
    // (CFrameVu1 0x12ED80); the ambient put back.
    DC_FUNCTION(0x173d00, "EdDrawOpenItemBox__Fv", void, EdDrawOpenItemBox, ())
    {
        Frame<0x30> frame;
        Pointer<FVector> color2(frame + 0x10);
        Pointer<FVector> color3(frame + 0x20);
        World &w = world();
        if (!w.itemBoxOpening && !w.itemBoxShut)
            return;
        Pointer<CFrame> itemBoxFrame = w.itemBoxFrame;
        if (itemBoxFrame)
        {
            CFrame_SetPosition(itemBoxFrame, ibox_pos);
            CFrame_SetRotation(w.itemBoxFrame, itemBoxRot().x, itemBoxRot().y, itemBoxRot().z);
        }
        MGGetAmbient(color2);
        sceVu0CopyVector(color3, color2);
        int itemBoxFrames = w.itemBoxFrames;
        if (itemBoxFrames < 20)
            color2->w = 128.0f * Float(itemBoxFrames) / 20.0f;
        if (w.itemBoxOpening)
            MGSetAmbient(color2);
        MGDraw(w.itemBoxItem);
        MGSetAmbient(color3);
    }

    // EdSetLightParam(float, int, EDIT_MAP_INFO *, CFrameVu1 *): it calls fptosi, MGSetBGColor, sceVu0CopyVector,
    // sceVu0ScaleVector, sceVu0AddVector, fptoui, MGSetFogParm, MGSetAmbient and others.
    DC_FUNCTION(0x188d50, "EdSetLightParam__FfiP13EDIT_MAP_INFOP9CFrameVu1", void, EdSetLightParam, (Float editNowTime, int edDrawSwitches, Pointer<EditMapInfo> editMapInfo, Pointer<CFrameVu1> frameVu1))
    {
        Frame<0x2f0> frame;
        Pointer<EdSetLightParamFrame> edSetLightParamFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> color2(frame + 0x100);
        Pointer<FVector> vector4(frame + 0x110);
        Pointer<FVector> vector5(frame + 0x120);
        Pointer<FMatrix> light2(frame + 0x130);
        Pointer<FVector> direction(frame + 0x140);
        Pointer<FVector> direction2(frame + 0x150);
        Pointer<FVector> direction3(frame + 0x160);
        Pointer<FMatrix> matrix(frame + 0x170);
        Pointer<FMatrix> matrix2(frame + 0x1b0);
        Pointer<FMatrix> color3(frame + 0x1f0);
        Pointer<FMatrix> matrix3(frame + 0x230);
        Pointer<FMatrix> matrix4(frame + 0x270);
        Pointer<FVector> vector6(frame + 0x2b0);
        Pointer<FVector> vector7(frame + 0x2c0);
        Pointer<FVector> vector8(frame + 0x2d0);
        Pointer<FVector> vector9(frame + 0x2e0);
        int n = fptosi(editNowTime);
        int n2 = fptosi(editNowTime) + 1;
        if (editMapInfo->timeStop)
            n2 = n;
        Float f = Float(n2) - editNowTime;
        Float f2 = 1.0f - f;
        if (n2 >= 12)
            n2 = 0;
        Pointer<EditFog> editFog;
        Pointer<EditFog> editFog2;
        if (edDrawSwitches)
        {
            MGSetBGColor2(0.0f, 0.0f, 0.0f, 0.0f);
            copyBlock(AddressOf(edSetLightParamFrame, fog), AddressOf(editMapInfo, fogs[n]), 20, 4);
            edSetLightParamFrame->fog.farZ *= 10.0f;
            edSetLightParamFrame->fog.nearZ *= 10.0f;
            editFog = AddressOf(edSetLightParamFrame, fog);
            editFog2 = editFog;
        }
        else
        {
            editFog = AddressOf(editMapInfo, fogs[n]);
            editFog2 = AddressOf(editMapInfo, fogs[n2]);
            sceVu0CopyVector(vector2, AddressOf(editMapInfo, bgColors[n]));
            sceVu0CopyVector(vector3, AddressOf(editMapInfo, bgColors[n2]));
            sceVu0ScaleVector(vector2, vector2, f);
            sceVu0ScaleVector(vector3, vector3, f2);
            sceVu0AddVector(vector, vector2, vector3);
            MGSetBGColor2(vector->x, vector->y, vector->z, vector->w);
        }
        Float fogNear = editFog->nearZ * f + editFog2->nearZ * f2;
        Float fogFar = editFog->farZ * f + editFog2->farZ * f2;
        int rgb = editFog->rgb[0];
        Float f3;
        if (rgb >= 0)
            f3 = Float(rgb);
        else
        {
            Float f4 = Float(int((uint32_t(rgb) >> 1) | (rgb & 1)));
            f3 = f4 + f4;
        }
        Float f4 = f3 * f;
        int rgb2 = editFog2->rgb[0];
        Float f5;
        if (rgb2 >= 0)
            f5 = Float(rgb2);
        else
        {
            Float f6 = Float(int((uint32_t(rgb2) >> 1) | (rgb2 & 1)));
            f5 = f6 + f6;
        }
        Float f6 = f4 + f5 * f2;
        int rgb3 = editFog->rgb[1];
        Float f7;
        if (rgb3 >= 0)
            f7 = Float(rgb3);
        else
        {
            Float f8 = Float(int((uint32_t(rgb3) >> 1) | (rgb3 & 1)));
            f7 = f8 + f8;
        }
        Float f8 = f7 * f;
        int rgb4 = editFog2->rgb[1];
        Float f9;
        if (rgb4 >= 0)
            f9 = Float(rgb4);
        else
        {
            Float f10 = Float(int((uint32_t(rgb4) >> 1) | (rgb4 & 1)));
            f9 = f10 + f10;
        }
        Float f10 = f8 + f9 * f2;
        int rgb5 = editFog->rgb[2];
        Float f11;
        if (rgb5 >= 0)
            f11 = Float(rgb5);
        else
        {
            Float f12 = Float(int((uint32_t(rgb5) >> 1) | (rgb5 & 1)));
            f11 = f12 + f12;
        }
        Float f12 = f11 * f;
        int rgb6 = editFog2->rgb[2];
        Float f13;
        if (rgb6 >= 0)
            f13 = Float(rgb6);
        else
        {
            Float f14 = Float(int((uint32_t(rgb6) >> 1) | (rgb6 & 1)));
            f13 = f14 + f14;
        }
        Float f14 = f12 + f13 * f2;
        fptoui(f6);
        fptoui(f10);
        fptoui(f14);
        Float fogMin = editFog->value0C * f + editFog2->value0C * f2;
        Float fogMax = editFog->value10 * f + editFog2->value10 * f2;
        int fptoui2 = fptoui(f6);
        int fptoui3 = fptoui(f10);
        MGSetFogParm(fogNear, fogFar, fptoui2, fptoui3, fptoui(f14), fogMin, fogMax);
        int n3 = editMapInfo.address + (n << 4);
        sceVu0CopyVector(vector4, n3 + 112);
        int n4 = editMapInfo.address + (n2 << 4);
        sceVu0CopyVector(vector5, n4 + 112);
        sceVu0ScaleVector(vector4, vector4, f);
        Float f15 = f2;
        sceVu0ScaleVector(vector5, vector5, f15);
        sceVu0AddVector(color2, vector4, vector5);
        MGSetAmbient(color2);
        int n5 = editMapInfo.address + (n << 6);
        sceVu0CopyMatrix(matrix3, n5 + 1072);
        int n6 = editMapInfo.address + (n2 << 6);
        sceVu0CopyMatrix(matrix4, n6 + 1072);
        sceVu0TransposeMatrix(matrix, n5 + 304);
        sceVu0TransposeMatrix(matrix2, n6 + 304);
        for (int i = 0; turn(i < 4); i++)
        {
            int n7 = i << 4;
            int n8 = n7 + bytes.address + 560;
            sceVu0ScaleVector(n8, n8, f);
            int n9 = n7 + bytes.address + 624;
            sceVu0ScaleVector(n9, n9, f2);
            sceVu0AddVector(n7 + bytes.address + 496, n8, n9);
            int n10 = n7 + bytes.address + 368;
            sceVu0ScaleVector(n10, n10, f);
            int n11 = n7 + bytes.address + 432;
            f15 = f2;
            sceVu0ScaleVector(n11, n11, f15);
            sceVu0AddVector(n7 + bytes.address + 304, n10, n11);
        }
        sceVu0Normalize(light2, light2);
        sceVu0Normalize(direction, direction);
        sceVu0Normalize(direction2, direction2);
        sceVu0Normalize(direction3, direction3);
        sceVu0TransposeMatrix(light2, light2);
        MGSetPLight(light2, color3);
        if (frameVu1)
        {
            Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(frameVu1);
            if (visual)
            {
                Pointer<MdtHeader> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
                if (mDTDataAddress && mDTDataAddress->colourCount)
                {
                    int colourOffset = mDTDataAddress->colourOffset;
                    MGGetBGColor(vector6);
                    sceVu0CopyVector(vector8, n3 + 2032);
                    sceVu0CopyVector(vector9, n4 + 2032);
                    sceVu0ScaleVector(vector8, vector8, f);
                    sceVu0ScaleVector(vector9, vector9, f2);
                    sceVu0AddVector(vector7, vector8, vector9);
                    vector6->x /= 128.0f;
                    vector6->y /= 128.0f;
                    vector6->z /= 128.0f;
                    vector7->x /= 128.0f;
                    vector7->y /= 128.0f;
                    vector7->z /= 128.0f;
                    for (int i = 0; turn(i < 32); i++)
                    {
                        int i2 = i & 3;
                        if (i < 0 && i2)
                            i2 -= 4;
                        if (i2 < 2)
                        {
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->x = vector6->x;
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->y = vector6->y;
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->z = vector6->z;
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->w = 1.0f;
                        }
                        else
                        {
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->x = vector7->x;
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->y = vector7->y;
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->z = vector7->z;
                            Pointer<FVector>(mDTDataAddress.address + colourOffset + i * 16)->w = 1.0f;
                        }
                    }
                    frameVu1->frame.attr.visualDirty = 1;
                }
            }
        }
    }

    // EdInitToEPInfo(INIT_PARTSINFO *, EPARTS_INFO_HEADER *): it calls strcpy, strlen.
    DC_FUNCTION(0x189570, "EdInitToEPInfo__FP14INIT_PARTSINFOP18EPARTS_INFO_HEADER", int, EdInitToEPInfo, (Pointer<InitPartsInfo> initPartsInfo, Pointer<EditPartsInfoHeader> editPartsInfoHeader))
    {
        editPartsInfoHeader->headerSize = 120;
        editPartsInfoHeader->width = initPartsInfo->width;
        editPartsInfoHeader->depth = initPartsInfo->depth;
        editPartsInfoHeader->word10 = initPartsInfo->word48;
        editPartsInfoHeader->cellMap = nullptr;
        for (int i = 0; turn(i < 6); i++)
        {
            *Pointer<uint32_t>(i * 4 + editPartsInfoHeader.address + 64) = *Pointer<uint32_t>(i * 4 + initPartsInfo.address + 76);
            *AddressOf(editPartsInfoHeader, gap040[i * 4 + 24]).as<uint32_t>() = 0;
        }
        Pointer<uint8_t> cellMap(editPartsInfoHeader.address + editPartsInfoHeader->headerSize);
        editPartsInfoHeader->cellMap = cellMap;
        for (int i = 0; turn(i < int(editPartsInfoHeader->width * editPartsInfoHeader->depth)); i++)
        {
            *cellMap = initPartsInfo->gap008[i * 2];
            cellMap++;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                editPartsInfoHeader->totalSize = cellMap.address - editPartsInfoHeader.address;
                return editPartsInfoHeader->totalSize;
            }
            loopTurned();
            *AddressOf(editPartsInfoHeader, gap040[i * 4 + 24]).as<uint32_t>() = cellMap.address;
            int n = int(AddressOf(initPartsInfo, gap04C[i * 32 + 24]).address);
            strcpy(cellMap, n);
            int strlen2 = strlen(n);
            cellMap[strlen2] = 0;
            cellMap[strlen2 + 1] = 0;
            cellMap = cellMap + strlen2 + 2;
            i++;
        }
    }

    // EdGetFadeColor(float *): a leaf (no calls).
    DC_FUNCTION(0x189820, "EdGetFadeColor__FPf", void, EdGetFadeColor, (Pointer<FVector> vector))
    {
        vector->x = fadeColour().red;
        vector->y = fadeColour().green;
        vector->z = fadeColour().blue;
        vector->w = fadeColour().alpha;
    }

    // GetMaxHeightCursor(float *): it calls fptosi.
    DC_FUNCTION(0x189a10, "GetMaxHeightCursor__FPf", Float, GetMaxHeightCursor, (Pointer<FVector> vector))
    {
        World &w = world();
        int n = 0;
        int areaRect;
        for (areaRect = 0; turn(areaRect < 8); areaRect++)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            Float x = editMapList->areaRects[areaRect].min.x;
            if (editMapList->areaRects[areaRect].max.x == x || editMapList->areaRects[areaRect].max.z == x)
                break;
        }
        if (!areaRect)
            return Float(0.0f);
        for (int areaRect2 = 0; turn(areaRect2 < areaRect); areaRect2++)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            Float x = vector->x;
            if (x <= editMapList->areaRects[areaRect2].max.x)
            {
                Float z = vector->z;
                if (z <= editMapList->areaRects[areaRect2].max.z && x >= editMapList->areaRects[areaRect2].min.x && z >= editMapList->areaRects[areaRect2].min.z)
                {
                    Float y = editMapList->areaRects[areaRect2].min.y;
                    if (Float(n) < y)
                        n = fptosi(y);
                }
            }
        }
        return Float(n);
    }

    // LimitEditCursorPos(float *, float *): it calls sceVu0CopyVector, sceVu0AddVector, GetMaxHeightCursor, VectorMin,
    // VectorMax, sceVu0SubVector, DistVector.
    DC_FUNCTION(0x189b80, "LimitEditCursorPos__FPfPf", void, LimitEditCursorPos, (Pointer<FVector> vector, Pointer<Float> a1))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> delta(frame + 0x90);
        World &w = world();
        sceVu0CopyVector(vector2, vector);
        sceVu0AddVector(vector, vector, a1);
        int areaRect;
        for (areaRect = 0; turn(areaRect < 8); areaRect++)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            Float x = editMapList->areaRects[areaRect].min.x;
            if (editMapList->areaRects[areaRect].max.x == x || editMapList->areaRects[areaRect].max.z == x)
                break;
        }
        if (!areaRect)
        {
            vector->y = 0.0f;
            return;
        }
        for (int areaRect2 = 0; turn(areaRect2 < areaRect); areaRect2++)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            Float x = vector->x;
            if (x <= editMapList->areaRects[areaRect2].max.x)
            {
                Float z = vector->z;
                if (z <= editMapList->areaRects[areaRect2].max.z && x >= editMapList->areaRects[areaRect2].min.x && z >= editMapList->areaRects[areaRect2].min.z)
                {
                    vector->y = GetMaxHeightCursor(vector);
                    return;
                }
            }
        }
        Float f = -1.0f;
        int n = -1;
        for (int areaRect2 = 0; turn(areaRect2 < areaRect); areaRect2++)
        {
            Pointer<EditMapInfo> editMapList = w.editMapList;
            Float x = vector2->x;
            if (x <= editMapList->areaRects[areaRect2].max.x)
            {
                Float z = vector2->z;
                if (z <= editMapList->areaRects[areaRect2].max.z && x >= editMapList->areaRects[areaRect2].min.x && z >= editMapList->areaRects[areaRect2].min.z)
                {
                    VectorMin(vector3, vector, AddressOf(editMapList, areaRects[areaRect2]));
                    VectorMax(vector3, vector3, AddressOf(editMapList, areaRects[areaRect2].min));
                    sceVu0SubVector(delta, vector3, vector);
                    delta->y = 0.0f;
                    Float distVector = DistVector(delta);
                    if (n < 0)
                    {
                        n = areaRect2;
                        f = distVector;
                    }
                    else if (distVector < f)
                    {
                        n = areaRect2;
                        f = distVector;
                    }
                }
            }
        }
        if (n >= 0)
        {
            Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapList, areaRects[n]);
            VectorMin(vector, vector, editAreaRect);
            VectorMax(vector, vector, AddressOf(editAreaRect, min));
            vector->y = GetMaxHeightCursor(vector);
            return;
        }
        int n2 = 0;
        Pointer<EditMapInfo> editMapList = w.editMapList;
        Float x = vector->x;
        Float x2 = x - editMapList->areaRects[0].max.x;
        if (x2 < 0.0f)
            x2 = -x2;
        Float x3 = x - editMapList->areaRects[0].min.x;
        if (x3 < 0.0f)
            x3 = -x3;
        Float z = vector->z;
        Float z2 = z - editMapList->areaRects[0].max.z;
        if (z2 < 0.0f)
            z2 = -z2;
        Float z3 = z - editMapList->areaRects[0].min.z;
        if (z3 < 0.0f)
            z3 = -z3;
        if (z2 >= z3)
            z2 = z3;
        if (x2 >= x3)
            x2 = x3;
        Float f2 = x2 + z2;
        for (int areaRect2 = 1; turn(areaRect2 < areaRect); areaRect2++)
        {
            Float x4 = x - editMapList->areaRects[areaRect2].max.x;
            if (x4 < 0.0f)
                x4 = -x4;
            Float x5 = x - editMapList->areaRects[areaRect2].min.x;
            if (x5 < 0.0f)
                x5 = -x5;
            Float z4 = z - editMapList->areaRects[areaRect2].max.z;
            if (z4 < 0.0f)
                z4 = -z4;
            Float z5 = z - editMapList->areaRects[areaRect2].min.z;
            if (z5 < 0.0f)
                z5 = -z5;
            if (z4 >= z5)
                z4 = z5;
            if (x4 >= x5)
                x4 = x5;
            Float f3 = x4 + z4;
            if (f3 < f2)
            {
                f2 = f3;
                n2 = areaRect2;
            }
        }
        Pointer<EditAreaRect> editAreaRect = AddressOf(editMapList, areaRects[n2]);
        VectorMin(vector, vector, editAreaRect);
        VectorMax(vector, vector, AddressOf(editAreaRect, min));
        vector->y = GetMaxHeightCursor(vector);
    }

    // EdItemGetMes(int, int, int, int): it calls ItemGetMes.
    DC_FUNCTION(0x173a70, "EdItemGetMes__Fiiii", void, EdItemGetMes, (int item, int a1, int btItemCount, int frames))
    {
        ItemGetMes(item, btItemCount, frames, 1);
    }
}
