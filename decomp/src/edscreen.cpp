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
    DC_FUNCTION(0x173aa0, "EdInitOpenItemBox__FP9CFrameVu1P9CFrameVu1", void, EdInitOpenItemBox, (int box, int item))
    {
        World &w = world();
        w.itemBoxShut = 0;
        w.itemBoxOpening = 0;
        w.itemBoxFrames = 0;
        w.itemBoxFrame = box;
        w.itemBoxItem = item;
    }

    // void EdSetOpenItemBox(float *pos, float *rot): the box opens (40 frames) at pos, turned rot (both copied).
    // a2 pos, s0 rot.
    DC_FUNCTION(0x173ac0, "EdSetOpenItemBox__FPfPf", void, EdSetOpenItemBox, (int pos3, int rot4))
    {
        World &w = world();
        if (!w.itemBoxFrame)
            return;
        w.itemBoxOpening = 1;
        w.itemBoxShut = 0;
        w.itemBoxFrames = 40;
        sceVu0CopyVector(ibox_pos, pos3);
        sceVu0CopyVector(ibox_rot, rot4);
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
        int itemBoxFrame = w.itemBoxFrame;
        if (!itemBoxFrame)
            return;
        CFrame_SetPosition(itemBoxFrame, ibox_pos);
        CFrame_SetRotation(w.itemBoxFrame, itemBoxRot().x, itemBoxRot().y, itemBoxRot().z);
        int frame2 = CFrame_SearchFrame(w.itemBoxFrame, 0x29a310 /* "top" */);
        CFrame_SetRotType(frame2, 2);
        Float f2;
        if (w.itemBoxOpening)
        {
            int itemBoxFrames = w.itemBoxFrames;
            if (itemBoxFrames < 21)
                return;
            f2 = -(1.5707964f - 1.5707964f * Float(itemBoxFrames - 20) / 20.0f);
        }
        else
        {
            int itemBoxFrames = w.itemBoxFrames;
            Float f3;
            if (itemBoxFrames >= 6)
                f3 = 1.5707964f - 1.5707964f * Float(itemBoxFrames - 5) / 5.0f;
            else
                f3 = 1.5707964f * Float(itemBoxFrames) / 5.0f;
            f2 = 0.2f * -f3;
        }
        CFrame_SetRotation(frame2, f2, 0.0f, 0.0f);
    }

    // void EdDrawOpenItemBox(): while the box opens: the box posed again, the ambient kept (MGGetAmbient to sp + 0x10,
    // copied to sp + 0x20), its alpha 128 n / 20 for the last 20 frames, set while opening; the item drawn
    // (CFrameVu1 0x12ED80); the ambient put back.
    DC_FUNCTION(0x173d00, "EdDrawOpenItemBox__Fv", void, EdDrawOpenItemBox, ())
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        World &w = world();
        if (!w.itemBoxOpening && !w.itemBoxShut)
            return;
        int itemBoxFrame = w.itemBoxFrame;
        if (itemBoxFrame)
        {
            CFrame_SetPosition(itemBoxFrame, ibox_pos);
            CFrame_SetRotation(w.itemBoxFrame, itemBoxRot().x, itemBoxRot().y, itemBoxRot().z);
        }
        MGGetAmbient(vector);
        sceVu0CopyVector(vector2, vector);
        int itemBoxFrames = w.itemBoxFrames;
        if (itemBoxFrames < 20)
            vector->w = 128.0f * Float(itemBoxFrames) / 20.0f;
        if (w.itemBoxOpening)
            MGSetAmbient(vector);
        MGDraw(w.itemBoxItem);
        MGSetAmbient(vector2);
    }

    // EdSetLightParam(float, int, EDIT_MAP_INFO *, CFrameVu1 *): it calls fptosi, MGSetBGColor, sceVu0CopyVector,
    // sceVu0ScaleVector, sceVu0AddVector, fptoui, MGSetFogParm, MGSetAmbient and others.
    DC_FUNCTION(0x188d50, "EdSetLightParam__FfiP13EDIT_MAP_INFOP9CFrameVu1", void, EdSetLightParam, (Float a0, int a1, Pointer<EditMapInfo> a2, Pointer<CFrameVu1> a3))
    {
        Frame<0x2f0> frame;
        Pointer<EdSetLightParamFrame> edSetLightParamFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<FVector> vector5(frame + 0x110);
        Pointer<FVector> vector6(frame + 0x120);
        Pointer<FMatrix> matrix(frame + 0x130);
        Pointer<FVector> vector7(frame + 0x140);
        Pointer<FVector> vector8(frame + 0x150);
        Pointer<FVector> vector9(frame + 0x160);
        Pointer<FMatrix> matrix2(frame + 0x170);
        Pointer<FMatrix> matrix3(frame + 0x1b0);
        Pointer<FMatrix> matrix4(frame + 0x1f0);
        Pointer<FMatrix> matrix5(frame + 0x230);
        Pointer<FMatrix> matrix6(frame + 0x270);
        Pointer<FVector> vector10(frame + 0x2b0);
        Pointer<FVector> vector11(frame + 0x2c0);
        Pointer<FVector> vector12(frame + 0x2d0);
        Pointer<FVector> vector13(frame + 0x2e0);
        int fptosi2 = fptosi(a0);
        int n = fptosi(a0) + 1;
        if (a2->timeStop)
            n = fptosi2;
        Float f2 = Float(n) - a0;
        Float f3 = 1.0f - f2;
        if (n >= 12)
            n = 0;
        Pointer<EditFog> editFog;
        Pointer<EditFog> editFog2;
        if (a1)
        {
            MGSetBGColor2(0.0f, 0.0f, 0.0f, 0.0f);
            copyBlock(AddressOf(edSetLightParamFrame, fog), AddressOf(a2, fogs[fptosi2]), 20, 4);
            edSetLightParamFrame->fog.farZ *= 10.0f;
            edSetLightParamFrame->fog.nearZ *= 10.0f;
            editFog = AddressOf(edSetLightParamFrame, fog);
            editFog2 = editFog;
        }
        else
        {
            editFog = AddressOf(a2, fogs[fptosi2]);
            editFog2 = AddressOf(a2, fogs[n]);
            sceVu0CopyVector(vector2, AddressOf(a2, bgColors[fptosi2]));
            sceVu0CopyVector(vector3, AddressOf(a2, bgColors[n]));
            sceVu0ScaleVector(vector2, vector2, f2);
            sceVu0ScaleVector(vector3, vector3, f3);
            sceVu0AddVector(vector, vector2, vector3);
            MGSetBGColor2(vector->x, vector->y, vector->z, vector->w);
        }
        Float f4 = editFog->nearZ * f2 + editFog2->nearZ * f3;
        Float f5 = editFog->farZ * f2 + editFog2->farZ * f3;
        int rgb = editFog->rgb[0];
        Float f6;
        if (rgb >= 0)
            f6 = Float(rgb);
        else
        {
            Float f7 = Float(int((uint32_t(rgb) >> 1) | (rgb & 1)));
            f6 = f7 + f7;
        }
        Float f7 = f6 * f2;
        int rgb2 = editFog2->rgb[0];
        Float f8;
        if (rgb2 >= 0)
            f8 = Float(rgb2);
        else
        {
            Float f9 = Float(int((uint32_t(rgb2) >> 1) | (rgb2 & 1)));
            f8 = f9 + f9;
        }
        Float f9 = f7 + f8 * f3;
        int rgb3 = editFog->rgb[1];
        Float f10;
        if (rgb3 >= 0)
            f10 = Float(rgb3);
        else
        {
            Float f11 = Float(int((uint32_t(rgb3) >> 1) | (rgb3 & 1)));
            f10 = f11 + f11;
        }
        Float f11 = f10 * f2;
        int rgb4 = editFog2->rgb[1];
        Float f12;
        if (rgb4 >= 0)
            f12 = Float(rgb4);
        else
        {
            Float f13 = Float(int((uint32_t(rgb4) >> 1) | (rgb4 & 1)));
            f12 = f13 + f13;
        }
        Float f13 = f11 + f12 * f3;
        int rgb5 = editFog->rgb[2];
        Float f14;
        if (rgb5 >= 0)
            f14 = Float(rgb5);
        else
        {
            Float f15 = Float(int((uint32_t(rgb5) >> 1) | (rgb5 & 1)));
            f14 = f15 + f15;
        }
        Float f15 = f14 * f2;
        int rgb6 = editFog2->rgb[2];
        Float f16;
        if (rgb6 >= 0)
            f16 = Float(rgb6);
        else
        {
            Float f17 = Float(int((uint32_t(rgb6) >> 1) | (rgb6 & 1)));
            f16 = f17 + f17;
        }
        Float f17 = f15 + f16 * f3;
        fptoui(f9);
        fptoui(f13);
        fptoui(f17);
        Float f18 = editFog->value0C * f2 + editFog2->value0C * f3;
        Float f19 = editFog->value10 * f2 + editFog2->value10 * f3;
        int fptoui2 = fptoui(f9);
        int fptoui3 = fptoui(f13);
        MGSetFogParm(f4, f5, fptoui2, fptoui3, fptoui(f17), f18, f19);
        int n2 = a2.address + (fptosi2 << 4);
        sceVu0CopyVector(vector5, n2 + 112);
        int n3 = a2.address + (n << 4);
        sceVu0CopyVector(vector6, n3 + 112);
        sceVu0ScaleVector(vector5, vector5, f2);
        Float f20 = f3;
        sceVu0ScaleVector(vector6, vector6, f20);
        sceVu0AddVector(vector4, vector5, vector6);
        MGSetAmbient(vector4);
        int n4 = a2.address + (fptosi2 << 6);
        sceVu0CopyMatrix(matrix5, n4 + 1072);
        int n5 = a2.address + (n << 6);
        sceVu0CopyMatrix(matrix6, n5 + 1072);
        sceVu0TransposeMatrix(matrix2, n4 + 304);
        sceVu0TransposeMatrix(matrix3, n5 + 304);
        for (int i = 0; turn(i < 4); i++)
        {
            int n6 = i << 4;
            int n7 = n6 + bytes.address + 560;
            sceVu0ScaleVector(n7, n7, f2);
            int n8 = n6 + bytes.address + 624;
            sceVu0ScaleVector(n8, n8, f3);
            sceVu0AddVector(n6 + bytes.address + 496, n7, n8);
            int n9 = n6 + bytes.address + 368;
            sceVu0ScaleVector(n9, n9, f2);
            int n10 = n6 + bytes.address + 432;
            f20 = f3;
            sceVu0ScaleVector(n10, n10, f20);
            sceVu0AddVector(n6 + bytes.address + 304, n9, n10);
        }
        sceVu0Normalize(matrix, matrix);
        sceVu0Normalize(vector7, vector7);
        sceVu0Normalize(vector8, vector8);
        sceVu0Normalize(vector9, vector9);
        sceVu0TransposeMatrix(matrix, matrix);
        MGSetPLight(matrix, matrix4);
        if (a3)
        {
            Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a3));
            if (visual)
            {
                Pointer<MdtHeader> mdtHeader(callAt<int>(visual->vtable->getMDTDataAddress, visual, Float(f20), Float(f5), Float(f18), Float(f19)));
                if (mdtHeader && mdtHeader->colourCount)
                {
                    Pointer<FVector> fVector(mdtHeader.address + mdtHeader->colourOffset);
                    MGGetBGColor(vector10);
                    sceVu0CopyVector(vector12, n2 + 2032);
                    sceVu0CopyVector(vector13, n3 + 2032);
                    sceVu0ScaleVector(vector12, vector12, f2);
                    sceVu0ScaleVector(vector13, vector13, f3);
                    sceVu0AddVector(vector11, vector12, vector13);
                    vector10->x /= 128.0f;
                    vector10->y /= 128.0f;
                    vector10->z /= 128.0f;
                    vector11->x /= 128.0f;
                    vector11->y /= 128.0f;
                    vector11->z /= 128.0f;
                    for (int i = 0; turn(i < 32); i++)
                    {
                        int i2 = i & 3;
                        if (i < 0 && i2)
                            i2 -= 4;
                        if (i2 < 2)
                        {
                            fVector[i].x = vector10->x;
                            fVector[i].y = vector10->y;
                            fVector[i].z = vector10->z;
                            fVector[i].w = 1.0f;
                        }
                        else
                        {
                            fVector[i].x = vector11->x;
                            fVector[i].y = vector11->y;
                            fVector[i].z = vector11->z;
                            fVector[i].w = 1.0f;
                        }
                    }
                    a3->frame.attr.visualDirty = 1;
                }
            }
        }
    }

    // EdInitToEPInfo(INIT_PARTSINFO *, EPARTS_INFO_HEADER *): it calls strcpy, strlen.
    DC_FUNCTION(0x189570, "EdInitToEPInfo__FP14INIT_PARTSINFOP18EPARTS_INFO_HEADER", int, EdInitToEPInfo, (Pointer<InitPartsInfo> a0, Pointer<EditPartsInfoHeader> a1))
    {
        a1->headerSize = 120;
        a1->width = a0->width;
        a1->depth = a0->depth;
        a1->word10 = a0->word48;
        a1->cellMap = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            *Pointer<uint32_t>(i * 4 + a1.address + 64) = *Pointer<uint32_t>(i * 4 + a0.address + 76);
            *Pointer<uint32_t>(int(AddressOf(a1, gap040[i * 4 + 24]).address)) = 0;
        }
        int i = a1.address + a1->headerSize;
        a1->cellMap = i;
        for (int i2 = 0; turn(i2 < int(a1->width * a1->depth)); i2++)
        {
            *Pointer<uint8_t>(i) = a0->gap008[i2 * 2];
            i++;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
            {
                a1->totalSize = i - a1.address;
                return a1->totalSize;
            }
            loopTurned();
            *Pointer<uint32_t>(int(AddressOf(a1, gap040[i2 * 4 + 24]).address)) = i;
            int n = int(AddressOf(a0, gap04C[i2 * 32 + 24]).address);
            strcpy(i, n);
            int n2 = i + strlen(n);
            *Pointer<uint8_t>(n2) = 0;
            *Pointer<uint8_t>(n2 + 1) = 0;
            i = n2 + 2;
            i2++;
        }
    }

    // EdGetFadeColor(float *): a leaf (no calls).
    DC_FUNCTION(0x189820, "EdGetFadeColor__FPf", void, EdGetFadeColor, (Pointer<FVector> a0))
    {
        a0->x = fadeColour().red;
        a0->y = fadeColour().green;
        a0->z = fadeColour().blue;
        a0->w = fadeColour().alpha;
    }

    // GetMaxHeightCursor(float *): it calls fptosi.
    DC_FUNCTION(0x189a10, "GetMaxHeightCursor__FPf", Float, GetMaxHeightCursor, (Pointer<FVector> a0))
    {
        World &w = world();
        int fptosi2 = 0;
        int i;
        for (i = 0; turn(i < 8); i++)
        {
            Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapList, areaRects[i]);
            Float x4 = editAreaRect->min.x;
            if (editAreaRect->max.x == x4 || editAreaRect->max.z == x4)
                break;
        }
        if (!i)
            return Float(0.0f);
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapList, areaRects[i2]);
            Float x4 = a0->x;
            if (x4 <= editAreaRect->max.x)
            {
                Float z = a0->z;
                if (z <= editAreaRect->max.z && x4 >= editAreaRect->min.x && z >= editAreaRect->min.z)
                {
                    Float y4 = editAreaRect->min.y;
                    if (Float(fptosi2) < y4)
                        fptosi2 = fptosi(y4);
                }
            }
        }
        return Float(fptosi2);
    }

    // LimitEditCursorPos(float *, float *): it calls sceVu0CopyVector, sceVu0AddVector, GetMaxHeightCursor, VectorMin,
    // VectorMax, sceVu0SubVector, DistVector.
    DC_FUNCTION(0x189b80, "LimitEditCursorPos__FPfPf", void, LimitEditCursorPos, (Pointer<FVector> a0, int a1))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        World &w = world();
        sceVu0CopyVector(vector, a0);
        sceVu0AddVector(a0, a0, a1);
        int i;
        for (i = 0; turn(i < 8); i++)
        {
            Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapList, areaRects[i]);
            Float x4 = editAreaRect->min.x;
            if (editAreaRect->max.x == x4 || editAreaRect->max.z == x4)
                break;
        }
        if (!i)
        {
            a0->y = 0.0f;
            return;
        }
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapList, areaRects[i2]);
            Float x4 = a0->x;
            if (x4 <= editAreaRect->max.x)
            {
                Float z = a0->z;
                if (z <= editAreaRect->max.z && x4 >= editAreaRect->min.x && z >= editAreaRect->min.z)
                {
                    a0->y = GetMaxHeightCursor(a0);
                    return;
                }
            }
        }
        Float f2 = -1.0f;
        int n = -1;
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            Pointer<EditAreaRect> editAreaRect = AddressOf(w.editMapList, areaRects[i2]);
            Float x4 = vector->x;
            if (x4 <= editAreaRect->max.x)
            {
                Float z = vector->z;
                if (z <= editAreaRect->max.z && x4 >= editAreaRect->min.x && z >= editAreaRect->min.z)
                {
                    VectorMin(vector2, a0, editAreaRect);
                    VectorMax(vector2, vector2, AddressOf(editAreaRect, min));
                    sceVu0SubVector(vector3, vector2, a0);
                    vector3->y = 0.0f;
                    Float distVector = DistVector(vector3);
                    if (n < 0)
                    {
                        n = i2;
                        f2 = distVector;
                    }
                    else if (distVector < f2)
                    {
                        n = i2;
                        f2 = distVector;
                    }
                }
            }
        }
        if (n >= 0)
        {
            int n2 = int(AddressOf(w.editMapList, areaRects[n]).address);
            VectorMin(a0, a0, n2);
            VectorMax(a0, a0, n2 + 16);
            a0->y = GetMaxHeightCursor(a0);
            return;
        }
        int n2 = 0;
        Pointer<EditMapInfo> editMapList = w.editMapList;
        Float x4 = a0->x;
        Float f3 = x4 - editMapList->areaRects[0].max.x;
        if (f3 < 0.0f)
            f3 = -f3;
        Float f4 = x4 - editMapList->areaRects[0].min.x;
        if (f4 < 0.0f)
            f4 = -f4;
        Float z = a0->z;
        Float f5 = z - editMapList->areaRects[0].max.z;
        if (f5 < 0.0f)
            f5 = -f5;
        Float f6 = z - editMapList->areaRects[0].min.z;
        if (f6 < 0.0f)
            f6 = -f6;
        if (f5 >= f6)
            f5 = f6;
        if (f3 >= f4)
            f3 = f4;
        Float f7 = f3 + f5;
        for (int i2 = 1; turn(i2 < i); i2++)
        {
            Float f8 = x4 - editMapList->areaRects[i2].max.x;
            if (f8 < 0.0f)
                f8 = -f8;
            Float f9 = x4 - editMapList->areaRects[i2].min.x;
            if (f9 < 0.0f)
                f9 = -f9;
            Float f10 = z - editMapList->areaRects[i2].max.z;
            if (f10 < 0.0f)
                f10 = -f10;
            Float f11 = z - editMapList->areaRects[i2].min.z;
            if (f11 < 0.0f)
                f11 = -f11;
            if (f10 >= f11)
                f10 = f11;
            if (f8 >= f9)
                f8 = f9;
            Float f12 = f8 + f10;
            if (f12 < f7)
            {
                f7 = f12;
                n2 = i2;
            }
        }
        int n3 = int(AddressOf(editMapList, areaRects[n2]).address);
        VectorMin(a0, a0, n3);
        VectorMax(a0, a0, n3 + 16);
        a0->y = GetMaxHeightCursor(a0);
    }

    // EdItemGetMes(int, int, int, int): it calls ItemGetMes.
    DC_FUNCTION(0x173a70, "EdItemGetMes__Fiiii", void, EdItemGetMes, (int a0, int a1, int a2, int a3))
    {
        ItemGetMes(a0, a2, a3, 1);
    }
}
