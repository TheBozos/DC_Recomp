// The menu's item-throwing window (DrawTrushItem): the items a throw would lose, as icons down a column beside a
// pulsing frame, under the "throw it away?" message. Its 60-frame pulse and first-call byte left guest RAM for the
// native world (world.h: trush...).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void DrawTrushItem(): CheckItemThrow fills 7 items and their counts (sp + 0x60, sp + 0x80); with none, and no
    // throw asked (0x1D9EBFC, a half), nothing. Else the throw's kind (0x1D9EC14) picks its first item from
    // {0, 3, 4} (0x293480; 0x293470's {3, 1, 3} copied too, unused); the menu texture (menuTexture) reloaded; the
    // pulse, 112 + 48 sin((frame - 60) pi / 60), as the frame's colour. For each of the three kinds (0x1D9EBFA's bit
    // kind + 1 set) that is the throw's, its 0x1D9EBFE[kind] items drawn 46 apart from y 126: the 42 x 42 frame from
    // (194, 214) of statusTexture at (312, y), and the item's icon (DrawIconParts) at (316, y + 6). The pulse
    // steps on (back to 0 at 60), the texture at 0x1DA6A1C reloaded, the message window made (187, unless it is
    // already), shown at alpha 128 and drawn at (52, 338).
    DC_FUNCTION(0x202120, "DrawTrushItem__Fv", void, DrawTrushItem, ())
    {
        Frame<0xe0> frame;
        Pointer<DrawTrushItemFrame> drawTrushItemFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        World &w = world();
        int i;
        for (int i2 = 0; turn(i2 < 7); i2++)
        {
            drawTrushItemFrame->items[i2] = 0;
            drawTrushItemFrame->counts[i2] = 0;
        }
        if (!CheckItemThrow(frame + 0x60, frame + 0x80) && !*Pointer<int16_t>(0x1d9ebfc))
            return;
        int itemCategory = itemMenuMode().itemCategory;
        Float f2 = asFloat(*Pointer<uint32_t>(0x293478));
        *Pointer<uint64_t>(frame + 0xc0) = *Pointer<uint64_t>(0x293470);
        *Pointer<uint32_t>(frame + 0xc0 + 8) = f2.bits;
        Float f3 = asFloat(*Pointer<uint32_t>(0x293488));
        *Pointer<uint64_t>(frame + 0xd0) = *Pointer<uint64_t>(0x293480);
        *Pointer<uint32_t>(frame + 0xd0 + 8) = f3.bits;
        int i2 = *Pointer<uint32_t>(itemCategory * 4 + drawTrushItemFrame.address + 208);
        int i3 = 126;
        MenuTextureReload(w.menuTexture);
        if (!w.trushStarted)
        {
            w.trushFrame = 0;
            w.trushStarted = 1;
        }
        int fptosi2 = fptosi(112.0f + 48.0f * sinf(3.1415927f * Float(w.trushFrame - 60) / 60.0f));
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 3)
                goto L1;
            loopTurned();
            if (*Pointer<int16_t>(0x1d9ebfa) & (1 << ((i4 + 1) & 31)) && itemCategory == i4)
                break;
            i4++;
        }
        i = 0;
        while (turn(i < *Pointer<int16_t>(AddressOf(g_ItemMenuMode, categoryCounts[i4]).address)))
        {
            intRect2->x = 194;
            intRect2->y = 214;
            intRect2->w = 42;
            intRect2->h = 42;
            intRect->x = 312;
            intRect->y = i3;
            intRect->w = 42;
            intRect->h = 41;
            int n = fptosi2 & 255;
            DrawMenu2DSprite2(w.statusTexture, intRect, intRect2, n, n, n, 128);
            DrawIconParts(drawTrushItemFrame->items[i2], 316, i3 + 6, 0, 640, 128, drawTrushItemFrame->counts[i2]);
            i3 += 46;
            i++;
            i2++;
        }
    L1:
        w.trushFrame++;
        if (w.trushFrame >= 60)
            w.trushFrame = 0;
        MenuTextureReload(atoraNameMes().fontTexture);
        if (atoraNameMes().mesId != 187)
            ClsMes_MakeMesWin(AtoraNameMes, 187);
        atoraNameMes().fitToText = 1;
        atoraNameMes().alpha = 128;
        DrawMenuClsMes(AtoraNameMes, 52, 338);
    }

    // int ItemThrowStep(float *, float *): a thrown item's step (its flight and its fall on the floor map).
    DC_FUNCTION(0x1d4260, "ItemThrowStep__FPfPf", int, ItemThrowStep, (Pointer<FVector> a0, Pointer<FVector> a1))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0xa0);
        World &w = world();
        vector->x = a0->x + a1->x;
        vector->y = a0->y + a1->y;
        vector->z = a0->z + a1->z;
        vector->w = 1.0f;
        a1->y -= 0.12f;
        sceVu0Normalize(frame + 0x80, a1.address);
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                int n = i * 1296 + w.nowMonstorUnit.address;
                if (Element(MonsterUnitWork, used, uint32_t(i2 * 4 + n + 0x55450)))
                {
                    Float distVector2 = DistVector2(n + (i2 << 4) + 0x55250, a0);
                    if (distVector2 <= 1.5f + w.nowMonstorUnit->work[i].radius[i2])
                        return 2;
                }
            }
        }
        w.workBuffer->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
        int hit = CheckHit(n1_Alloc, setCollisionData(w.nowDngMap, n1_Alloc, a0, 20.0f, 1.5f), a0, vector, frame + 0x90, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(a0.address, vector.address);
            return 0;
        }
        sceVu0CopyVector(vector2.address, n1_Alloc + hit * 80 + 48);
        sceVu0Normalize(vector2.address, vector2.address);
        ReflectionPlane(vector2, frame + 0x90, a0, a1);
        sceVu0CopyVector(a0.address, frame + 0x90);
        a0->x += 1.3f * vector2->x;
        a0->y += 1.3f * vector2->y;
        a0->z += 1.3f * vector2->z;
        a1->x *= 0.4f;
        a1->y *= 0.4f;
        a1->z *= 0.4f;
        return 1;
    }

    // setShotVector(float *, float, float, float): it calls sceVu0UnitMatrix, sceVu0RotMatrixX, sceVu0RotMatrixY,
    // sceVu0ApplyMatrix.
    DC_FUNCTION(0x1d4100, "setShotVector__FPffff", void, setShotVector, (Pointer<FVector> a0, Float a1, Float a2, Float a3))
    {
        Frame<0xb0> frame;
        a0->x = 0.0f;
        a0->y = 0.0f;
        a0->z = a1;
        a0->w = 1.0f;
        sceVu0UnitMatrix(frame + 0x70);
        sceVu0RotMatrixX(frame + 0x30, frame + 0x70, a3);
        sceVu0RotMatrixY(frame + 0x30, frame + 0x30, a2);
        sceVu0ApplyMatrix(a0.address, frame + 0x30, a0.address);
    }

    // getCharacterVector(float *, float): it calls CFrame::GetRotation, sceVu0UnitMatrix, sceVu0RotMatrixY,
    // sceVu0RotMatrixX, sceVu0MulMatrix, sceVu0ApplyMatrix.
    DC_FUNCTION(0x1d41a0, "getCharacterVector__FPff", void, getCharacterVector, (int a0, Float a1))
    {
        Frame<0x110> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x27ead0);
        CFrame_GetRotation(charaMain().rootFrame, frame + 0x40);
        sceVu0UnitMatrix(frame + 0x90);
        sceVu0RotMatrixY(frame + 0x90, frame + 0x90, asFloat(*Pointer<uint32_t>(frame + 0x44)));
        sceVu0UnitMatrix(frame + 0xd0);
        sceVu0RotMatrixX(frame + 0xd0, frame + 0xd0, a1);
        sceVu0MulMatrix(frame + 0x50, frame + 0x90, frame + 0xd0);
        sceVu0ApplyMatrix(a0, frame + 0x50, frame + 0x30);
    }

    // CMainItemModel::GetFreeCashNo(): a leaf (no calls).
    DC_FUNCTION(0x1d4540, "GetFreeCashNo__14CMainItemModelFv", int, CMainItemModel_GetFreeCashNo, (Pointer<CMainItemModel> self))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            if (!self->cashFrames[i])
                return i;
        }
        return -1;
    }

    // CMainItemModel::GetFreeModelNo(): a leaf (no calls).
    DC_FUNCTION(0x1d4590, "GetFreeModelNo__14CMainItemModelFv", int, CMainItemModel_GetFreeModelNo, (Pointer<CMainItemModel> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (self->states[i] == -1)
                return i;
        }
        return -1;
    }

    // CMainItemModel::SetCashModel(int, unsigned int *, unsigned int *, int): it calls CMainItemModel::GetFreeCashNo,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer,
    // CTextureManager::LoadTextureBlockEX, LoadMDSFile, CMainItemModel::GetFreeModelNo.
    DC_FUNCTION(0x1d45e0, "SetCashModel__14CMainItemModelFiPUiPUii", int, CMainItemModel_SetCashModel, (Pointer<CMainItemModel> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x90);
        int freeCashNo = CMainItemModel_GetFreeCashNo(self);
        if (freeCashNo == -1)
            return -1;
        BtItemCashArea[freeCashNo * 4 + 2] = 0;
        int n = BtItemCashArea[freeCashNo * 4] + (BtItemCashArea[freeCashNo * 4 + 2] << 4);
        CDataAlloc2_1_Alloc(BtItemCashArea + freeCashNo * 4, (a4 >> 4) + 1);
        memcpy(n, a3, a4);
        CTextureManager_DeleteTextureBlock(TexManager, freeCashNo + 56);
        CTextureManager_CleanUpBuffer(TexManager);
        uint64_t dword10 = cashModelArgs().dword10;
        *Pointer<Quad>(textureFileEntry.address) = *Pointer<Quad>(0x27eae0);
        *Pointer<uint64_t>(textureFileEntry.address + 16) = dword10;
        textureFileEntry->name = n;
        int n2 = freeCashNo + 56;
        textureFileEntry->slot = n2;
        CTextureManager_LoadTextureBlockEX(TexManager, n2, textureFileEntry);
        self->cashFrames[freeCashNo] = Pointer<CFrame>(LoadMDSFile2(a2, BtItemCashArea + freeCashNo * 4, 0, 0, 0));
        self->cashRefs[freeCashNo] = 1;
        self->cashItems[freeCashNo] = a1;
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        self->states[freeModelNo] = 0;
        self->cashes[freeModelNo] = freeCashNo;
        return freeModelNo;
    }

    // CMainItemModel::DeleteModel(int): it calls printf.
    DC_FUNCTION(0x1d4770, "DeleteModel__14CMainItemModelFi", void, CMainItemModel_DeleteModel, (Pointer<CMainItemModel> self, int a1))
    {
        Pointer<CMainItemModel> mainItemModel2 = AddressOf(self, cashFrames[int(self->cashes[a1])]).as<CMainItemModel>();
        mainItemModel2->cashRefs[0]--;
        Pointer<CMainItemModel> mainItemModel3 = AddressOf(self, cashFrames[int(self->cashes[a1])]).as<CMainItemModel>();
        if (mainItemModel3->cashRefs[0] <= 0)
        {
            mainItemModel3->cashFrames[0] = nullptr;
            self->cashRefs[int(self->cashes[a1])] = 0;
            printf(int(0x29ce88 /* "remove !!\n" */), int(mainItemModel2.address), int(AddressOf(self, cashFrames[a1]).address));
        }
        self->states[a1] = -1;
        self->cashes[a1] = -1;
    }

    // CMainItemModel::SetHandModel(int): it calls CMainItemModel::GetFreeModelNo, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1d4820, "SetHandModel__14CMainItemModelFi", int, CMainItemModel_SetHandModel, (Pointer<CMainItemModel> self, int a1))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        if (freeModelNo == -1)
            return -1;
        self->states[freeModelNo] = 1;
        int n = int(AddressOf(self, frames[freeModelNo]).address);
        CFrame_SetPosition2(n, 0.0f, 0.0f, 0.0f);
        CFrame_SetRotation(n, 1.5707964f, 0.0f, 0.0f);
        self->cashes[freeModelNo] = self->cashes[a1];
        int n2 = int(AddressOf(self, cashFrames[int(self->cashes[a1])]).address);
        ++*Pointer<uint32_t>(n2 + 48);
        printf(int(0x29cea0 /* "code = %d, lock = %d\n" */), freeModelNo, int(self->cashRefs[int(self->cashes[a1])]));
        return freeModelNo;
    }
}
