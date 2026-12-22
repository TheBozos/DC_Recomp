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
        Pointer<uint32_t> values(frame + 0xc0);
        Pointer<uint32_t> values2(frame + 0xd0);
        World &w = world();
        for (int count2 = 0; turn(count2 < 7); count2++)
        {
            drawTrushItemFrame->items[count2] = 0;
            drawTrushItemFrame->counts[count2] = 0;
        }
        if (!CheckItemThrow(AddressOf(drawTrushItemFrame, items[0]), AddressOf(drawTrushItemFrame, counts[0])) && !g_ItemMenuMode->weaponFlag)
            return;
        int itemCategory = itemMenuMode().itemCategory;
        copyBytes(values, 0x293470, 12);
        copyBytes(values2, 0x293480, 12);
        int count2 = values2[itemCategory];
        int y = 126;
        MenuTextureReload(w.menuTexture);
        if (!w.trushStarted)
        {
            w.trushFrame = 0;
            w.trushStarted = 1;
        }
        int n = fptosi(112.0f + 48.0f * sinf(3.1415927f * Float(w.trushFrame - 60) / 60.0f));
        int categoryCount;
        for (categoryCount = 0; turn(categoryCount < 3); categoryCount++)
        {
            if (g_ItemMenuMode->categoryBits & (1 << ((categoryCount + 1) & 31)) && itemCategory == categoryCount)
                break;
        }
        if (categoryCount < 3)
        {
            int categoryCounts = 0;
            while (turn(categoryCounts < g_ItemMenuMode->categoryCounts[categoryCount]))
            {
                *intRect2 = {194, 214, 42, 42};
                *intRect = {312, y, 42, 41};
                int n2 = n & 255;
                DrawMenu2DSprite2(w.statusTexture, intRect, intRect2, n2, n2, n2, 128);
                DrawIconParts(drawTrushItemFrame->items[count2], 316, y + 6, 0, 640, 128, drawTrushItemFrame->counts[count2]);
                y += 46;
                categoryCounts++;
                count2++;
            }
        }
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
    DC_FUNCTION(0x1d4260, "ItemThrowStep__FPfPf", int, ItemThrowStep, (Pointer<FVector> vector, Pointer<FVector> delta))
    {
        Frame<0xb0> frame;
        Pointer<FVector> q(frame + 0x70);
        Pointer<FVector> direction(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> direction2(frame + 0xa0);
        World &w = world();
        *q = {vector->x + delta->x, vector->y + delta->y, vector->z + delta->z, 1.0f};
        delta->y -= 0.12f;
        sceVu0Normalize(direction, delta);
        for (int i = 0; turn(i < 16); i++)
        {
            for (int radiu = 0; turn(radiu < 16); radiu++)
            {
                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                if (nowMonstorUnit->work[i].used[radiu])
                {
                    Float distVector = DistVector2(AddressOf(nowMonstorUnit, work[i].pos[radiu]), vector);
                    if (distVector <= 1.5f + w.nowMonstorUnit->work[i].radius[radiu])
                        return 2;
                }
            }
        }
        w.workBuffer->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
        int hit = CheckHit(n1_Alloc, setCollisionData(w.nowDngMap, n1_Alloc, vector, 20.0f, 1.5f), vector, q, vector2, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(vector, q);
            return 0;
        }
        sceVu0CopyVector(direction2, n1_Alloc + hit * 80 + 48);
        sceVu0Normalize(direction2, direction2);
        ReflectionPlane(direction2, vector2, vector, delta);
        sceVu0CopyVector(vector, vector2);
        vector->x += 1.3f * direction2->x;
        vector->y += 1.3f * direction2->y;
        vector->z += 1.3f * direction2->z;
        delta->x *= 0.4f;
        delta->y *= 0.4f;
        delta->z *= 0.4f;
        return 1;
    }

    // setShotVector(float *, float, float, float): it calls sceVu0UnitMatrix, sceVu0RotMatrixX, sceVu0RotMatrixY,
    // sceVu0ApplyMatrix.
    DC_FUNCTION(0x1d4100, "setShotVector__FPffff", void, setShotVector, (Pointer<FVector> vector, Float z, Float dunEyeYaw, Float dunEyePitch))
    {
        Frame<0xb0> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FMatrix> matrix2(frame + 0x70);
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = z;
        vector->w = 1.0f;
        sceVu0UnitMatrix(matrix2);
        sceVu0RotMatrixX(matrix, matrix2, dunEyePitch);
        sceVu0RotMatrixY(matrix, matrix, dunEyeYaw);
        sceVu0ApplyMatrix(vector, matrix, vector);
    }

    // getCharacterVector(float *, float): it calls CFrame::GetRotation, sceVu0UnitMatrix, sceVu0RotMatrixY,
    // sceVu0RotMatrixX, sceVu0MulMatrix, sceVu0ApplyMatrix.
    DC_FUNCTION(0x1d41a0, "getCharacterVector__FPff", void, getCharacterVector, (Pointer<Float> a0, Float a1))
    {
        Frame<0x110> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> out(frame + 0x40);
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FMatrix> matrix2(frame + 0x90);
        Pointer<FMatrix> matrix3(frame + 0xd0);
        copyBytes(vector, 0x27ead0, 16);
        CFrame_GetRotation(charaMain().rootFrame, out);
        sceVu0UnitMatrix(matrix2);
        sceVu0RotMatrixY(matrix2, matrix2, out->y);
        sceVu0UnitMatrix(matrix3);
        sceVu0RotMatrixX(matrix3, matrix3, a1);
        sceVu0MulMatrix(matrix, matrix2, matrix3);
        sceVu0ApplyMatrix(a0, matrix, vector);
    }

    // CMainItemModel::GetFreeCashNo(): a leaf (no calls).
    DC_FUNCTION(0x1d4540, "GetFreeCashNo__14CMainItemModelFv", int, CMainItemModel_GetFreeCashNo, (Pointer<CMainItemModel> self))
    {
        for (int cashFrame = 0; turn(cashFrame < 6); cashFrame++)
        {
            if (!self->cashFrames[cashFrame])
                return cashFrame;
        }
        return -1;
    }

    // CMainItemModel::GetFreeModelNo(): a leaf (no calls).
    DC_FUNCTION(0x1d4590, "GetFreeModelNo__14CMainItemModelFv", int, CMainItemModel_GetFreeModelNo, (Pointer<CMainItemModel> self))
    {
        for (int state = 0; turn(state < 16); state++)
        {
            if (self->states[state] == -1)
                return state;
        }
        return -1;
    }

    // CMainItemModel::SetCashModel(int, unsigned int *, unsigned int *, int): it calls CMainItemModel::GetFreeCashNo,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer,
    // CTextureManager::LoadTextureBlockEX, LoadMDSFile, CMainItemModel::GetFreeModelNo.
    DC_FUNCTION(0x1d45e0, "SetCashModel__14CMainItemModelFiPUiPUii", int, CMainItemModel_SetCashModel, (Pointer<CMainItemModel> self, int cashItems, Pointer<int> file, Pointer<int> size, int size2))
    {
        Frame<0xb0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x90);
        Pointer<uint64_t> value(frame + 0xa0);
        int freeCashNo = CMainItemModel_GetFreeCashNo(self);
        if (freeCashNo == -1)
            return -1;
        BtItemCashArea[freeCashNo * 4 + 2] = 0;
        int name = BtItemCashArea[freeCashNo * 4] + (BtItemCashArea[freeCashNo * 4 + 2] << 4);
        CDataAlloc2_1_Alloc(BtItemCashArea + freeCashNo * 4, (size2 >> 4) + 1);
        memcpy(name, size, size2);
        CTextureManager_DeleteTextureBlock(TexManager, freeCashNo + 56);
        CTextureManager_CleanUpBuffer(TexManager);
        uint64_t dword10 = cashModelArgs().dword10;
        copyBytes(textureFileEntry, 0x27eae0, 16);
        *value = dword10;
        textureFileEntry->name = name;
        int slot = freeCashNo + 56;
        textureFileEntry->slot = slot;
        CTextureManager_LoadTextureBlockEX(TexManager, slot, textureFileEntry);
        self->cashFrames[freeCashNo] = LoadMDSFile2(file, BtItemCashArea + freeCashNo * 4, 0, 0, 0).as<CFrame>();
        self->cashRefs[freeCashNo] = 1;
        self->cashItems[freeCashNo] = cashItems;
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        self->states[freeModelNo] = 0;
        self->cashes[freeModelNo] = freeCashNo;
        return freeModelNo;
    }

    // CMainItemModel::DeleteModel(int): it calls printf.
    DC_FUNCTION(0x1d4770, "DeleteModel__14CMainItemModelFi", void, CMainItemModel_DeleteModel, (Pointer<CMainItemModel> self, int cashe))
    {
        int cashes = self->cashes[cashe];
        self->cashRefs[cashes]--;
        int cashes2 = self->cashes[cashe];
        if (self->cashRefs[cashes2] <= 0)
        {
            self->cashFrames[cashes2] = nullptr;
            self->cashRefs[self->cashes[cashe]] = 0;
            printf(0x29ce88 /* "remove !!\n" */, AddressOf(self, cashFrames[cashes]), AddressOf(self, cashFrames[cashe]));
        }
        self->states[cashe] = -1;
        self->cashes[cashe] = -1;
    }

    // CMainItemModel::SetHandModel(int): it calls CMainItemModel::GetFreeModelNo, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1d4820, "SetHandModel__14CMainItemModelFi", int, CMainItemModel_SetHandModel, (Pointer<CMainItemModel> self, int cashe))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        if (freeModelNo == -1)
            return -1;
        self->states[freeModelNo] = 1;
        Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[freeModelNo]);
        CFrame_SetPosition2(itemModelFrame, 0.0f, 0.0f, 0.0f);
        CFrame_SetRotation(itemModelFrame, 1.5707964f, 0.0f, 0.0f);
        self->cashes[freeModelNo] = self->cashes[cashe];
        int cashes = self->cashes[cashe];
        self->cashRefs[cashes]++;
        printf(0x29cea0 /* "code = %d, lock = %d\n" */, freeModelNo, self->cashRefs[self->cashes[cashe]]);
        return freeModelNo;
    }
}
