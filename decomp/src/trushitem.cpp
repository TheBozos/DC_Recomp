// The menu's item-throwing window (DrawTrushItem): the items a throw would lose, as icons down a column beside a
// pulsing frame, under the "throw it away?" message. Its 60-frame pulse and first-call byte left guest RAM for the
// native world (world.h: trush...).
#include "dc/decomp/functions.h"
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

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sh(uint32_t a, const Call &call)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kMenuTextureReload = 0x22d0e0, kMes = 0x1da52d0;
    }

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
        World &w = world();
        int i, itemCategory, n, n2, i2, i3, fptosi2, i4, i5, n3;
        Pointer<DrawTrushItemFrame> drawTrushItemFrame, drawTrushItemFrame2;
        Float f, f2;
        for (i = 0; turn(i < 7); i++)
        {
            drawTrushItemFrame = Pointer<DrawTrushItemFrame>((i << 2) + (frame + 0));
            drawTrushItemFrame->items[0] = 0;
            drawTrushItemFrame->counts[0] = 0;
        }
        if (!CheckItemThrow(frame + 0x60, frame + 0x80) && !*Pointer<int16_t>(0x1d9ebfc))
            return;
        itemCategory = itemMenuMode().itemCategory;
        n = frame + 0xc0;
        f = asFloat(*Pointer<uint32_t>(0x293478));
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x293470);
        *Pointer<uint32_t>(n + 8) = f.bits;
        n2 = frame + 0xd0;
        f2 = asFloat(*Pointer<uint32_t>(0x293488));
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x293480);
        *Pointer<uint32_t>(n2 + 8) = f2.bits;
        i2 = *Pointer<uint32_t>((itemCategory << 2) + (frame + 0) + 208);
        i3 = 126;
        MenuTextureReload(w.menuTexture);
        if (!w.trushStarted)
        {
            w.trushFrame = 0;
            w.trushStarted = 1;
        }
        fptosi2 = fptosi(112.0f + 48.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(int(w.trushFrame - 60)) / 60.0f));
        i4 = 0;
        for (;;)
        {
            if (i4 >= 3)
                goto L1;
            loopTurned();
            if (*Pointer<int16_t>(0x1d9ebfa) & (1 << ((i4 + 1) & 31)) && itemCategory == i4)
                break;
            i4++;
        }
        i5 = 0;
        while (turn(i5 < *Pointer<int16_t>((i4 << 1) + 0x1d9ebfe)))
        {
            Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0xc2)).bits;
            Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0xd6)).bits;
            Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x2a)).bits;
            Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x2a)).bits;
            Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0x138)).bits;
            Member(IntRect, y, frame + 0xa4) = i3;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x2a)).bits;
            Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x29)).bits;
            n3 = fptosi2 & 255;
            DrawMenu2DSprite2(w.statusTexture, frame + 0xa0, frame + 0xb0, n3, n3, n3, 128);
            drawTrushItemFrame2 = Pointer<DrawTrushItemFrame>((i2 << 2) + (frame + 0));
            DrawIconParts(drawTrushItemFrame2->items[0], 316, i3 + 6, 0, 640, 128, drawTrushItemFrame2->counts[0]);
            i3 += 46;
            i5++;
            i2++;
        }
    L1:
        w.trushFrame++;
        if (int(w.trushFrame) >= 60)
            w.trushFrame = 0;
        MenuTextureReload(atoraNameMes().fontTexture);
        if (atoraNameMes().mesId != 187)
            ClsMes_MakeMesWin(kMes, 187);
        atoraNameMes().fitToText = 1;
        atoraNameMes().alpha = 128;
        DrawMenuClsMes(kMes, 52, 338);
    }

    // int ItemThrowStep(float *, float *): a thrown item's step (its flight and its fall on the floor map).
    DC_FUNCTION(0x1d4260, "ItemThrowStep__FPfPf", int, ItemThrowStep, (Pointer<FVector> a0, Pointer<FVector> a1))
    {
        Frame<0xb0> frame;
        World &w = world();
        Pointer<FVector>(frame + 0x70)->x = (asFloat(a0->x) + asFloat(a1->x)).bits;
        Member(FVector, y, frame + 0x74) = (asFloat(a0->y) + asFloat(a1->y)).bits;
        Member(FVector, z, frame + 0x78) = (asFloat(a0->z) + asFloat(a1->z)).bits;
        Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
        a1->y = (asFloat(a1->y) - asFloat(*Pointer<uint32_t>(0x2a1d10))).bits;
        sceVu0Normalize(frame + 0x80, a1.address);
        int n;
        int n2;
        int n3;
        int n4;
        Float distVector2;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                n = i * 9;
                n2 = n * 144;
                n3 = n2 + w.nowMonstorUnit;
                n4 = i2 << 2;
                if (Element(MonsterUnitWork, used, uint32_t(n4 + n3 + 0x55450)))
                {
                    distVector2 = DistVector2(n3 + (i2 << 4) + 0x55250, a0);
                    if (distVector2 <= 1.5f + asFloat(Element(MonsterUnitWork, radius, uint32_t(n4 + (n2 + w.nowMonstorUnit) + 0x55390))))
                        return 2;
                }
            }
        }
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
        int hit = CheckHit(n1_Alloc, setCollisionData(w.nowDngMap, n1_Alloc, a0, 20.0f, 1.5f), a0, frame + 0x70, frame + 0x90, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(a0.address, frame + 0x70);
            return 0;
        }
        sceVu0CopyVector(frame + 0xa0, n1_Alloc + hit * 80 + 48);
        int n5 = frame + 0xa0;
        sceVu0Normalize(n5, n5);
        ReflectionPlane(frame + 0xa0, frame + 0x90, a0, a1);
        sceVu0CopyVector(a0.address, frame + 0x90);
        a0->x = (asFloat(a0->x) + asFloat(*Pointer<uint32_t>(0x2a1da8)) * asFloat(Pointer<FVector>(frame + 0xa0)->x)).bits;
        a0->y = (asFloat(a0->y) + asFloat(*Pointer<uint32_t>(0x2a1da8)) * asFloat(Member(FVector, y, frame + 0xa4))).bits;
        a0->z = (asFloat(a0->z) + asFloat(*Pointer<uint32_t>(0x2a1da8)) * asFloat(Member(FVector, z, frame + 0xa8))).bits;
        a1->x = (asFloat(a1->x) * asFloat(*Pointer<uint32_t>(0x2a1b5c))).bits;
        a1->y = (asFloat(a1->y) * asFloat(*Pointer<uint32_t>(0x2a1b5c))).bits;
        a1->z = (asFloat(a1->z) * asFloat(*Pointer<uint32_t>(0x2a1b5c))).bits;
        return 1;
    }

    // setShotVector(float *, float, float, float): it calls sceVu0UnitMatrix, sceVu0RotMatrixX, sceVu0RotMatrixY,
    // sceVu0ApplyMatrix.
    DC_FUNCTION(0x1d4100, "setShotVector__FPffff", void, setShotVector, (Pointer<FVector> a0, Float a1, Float a2, Float a3))
    {
        Frame<0xb0> frame;
        a0->x = 0;
        a0->y = 0;
        a0->z = a1.bits;
        a0->w = Float(1.0f).bits;
        sceVu0UnitMatrix(frame + 0x70);
        sceVu0RotMatrixX(frame + 0x30, frame + 0x70, a3);
        int n = frame + 0x30;
        sceVu0RotMatrixY(n, n, a2);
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
        int n = frame + 0x90;
        sceVu0RotMatrixY(n, n, asFloat(*Pointer<uint32_t>(frame + 0x44)));
        sceVu0UnitMatrix(frame + 0xd0);
        int n2 = frame + 0xd0;
        sceVu0RotMatrixX(n2, n2, a1);
        sceVu0MulMatrix(frame + 0x50, frame + 0x90, frame + 0xd0);
        sceVu0ApplyMatrix(a0, frame + 0x50, frame + 0x30);
    }

    // CMainItemModel::GetFreeCashNo(): a leaf (no calls).
    DC_FUNCTION(0x1d4540, "GetFreeCashNo__14CMainItemModelFv", int, CMainItemModel_GetFreeCashNo, (Pointer<CMainItemModel> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 6)
                return -1;
            loopTurned();
            if (!self->cashFrames[i])
                return i;
            i++;
        }
    }

    // CMainItemModel::GetFreeModelNo(): a leaf (no calls).
    DC_FUNCTION(0x1d4590, "GetFreeModelNo__14CMainItemModelFv", int, CMainItemModel_GetFreeModelNo, (Pointer<CMainItemModel> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return -1;
            loopTurned();
            if (self->states[i] == 0xffffffff)
                return i;
            i++;
        }
    }

    // CMainItemModel::SetCashModel(int, unsigned int *, unsigned int *, int): it calls CMainItemModel::GetFreeCashNo,
    // CDataAlloc2_1_::Alloc, memcpy, CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpBuffer,
    // CTextureManager::LoadTextureBlockEX, LoadMDSFile, CMainItemModel::GetFreeModelNo.
    DC_FUNCTION(0x1d45e0, "SetCashModel__14CMainItemModelFiPUiPUii", int, CMainItemModel_SetCashModel, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        int freeCashNo = CMainItemModel_GetFreeCashNo(self);
        if (freeCashNo == -1)
            return -1;
        int n = freeCashNo << 4;
        int n2 = n + 0x1f067e8;
        *Pointer<uint32_t>(n2) = 0;
        int n3 = n + 0x1f067e0;
        int n4 = *Pointer<uint32_t>(n3) + (*Pointer<uint32_t>(n2) << 4);
        CDataAlloc2_1_Alloc(n3, (a4 >> 4) + 1);
        memcpy(n4, a3, a4);
        CTextureManager_DeleteTextureBlock(0x1c75870, freeCashNo + 56);
        CTextureManager_CleanUpBuffer(0x1c75870);
        int n5 = frame + 0x90;
        uint64_t dword10 = cashModelArgs().dword10;
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x27eae0);
        *Pointer<uint64_t>(n5 + 16) = dword10;
        Pointer<TextureFileEntry>(frame + 0x90)->name = n4;
        int n6 = freeCashNo + 56;
        Member(TextureFileEntry, slot, frame + 0x94) = n6;
        CTextureManager_LoadTextureBlockEX(0x1c75870, n6, n5);
        int loadMDSFile2 = LoadMDSFile2(a2, n3, 0, 0, 0);
        Pointer<CMainItemModel> mainItemModel2(self + (freeCashNo << 2));
        mainItemModel2->cashFrames[0] = loadMDSFile2;
        mainItemModel2->cashRefs[0] = 1;
        mainItemModel2->cashItems[0] = a1;
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        Pointer<CMainItemModel> mainItemModel3((freeModelNo << 2) + self);
        mainItemModel3->states[0] = 0;
        mainItemModel3->cashes[0] = freeCashNo;
        return freeModelNo;
    }

    // CMainItemModel::DeleteModel(int): it calls printf.
    DC_FUNCTION(0x1d4770, "DeleteModel__14CMainItemModelFi", void, CMainItemModel_DeleteModel, (Pointer<CMainItemModel> self, int a1))
    {
        int n = a1 << 2;
        Pointer<CMainItemModel> mainItemModel2(n + self.address);
        int n2 = mainItemModel2.address + 136;
        Pointer<CMainItemModel> mainItemModel3((mainItemModel2->cashes[0] << 2) + self.address);
        mainItemModel3->cashRefs[0]--;
        Pointer<CMainItemModel> mainItemModel4((mainItemModel2->cashes[0] << 2) + self.address);
        if (int(mainItemModel4->cashRefs[0]) <= 0)
        {
            mainItemModel4->cashFrames[0] = 0;
            self->cashRefs[int(Element(CMainItemModel, cashes, uint32_t(n2)))] = 0;
            printf(int(0x29ce88), int(mainItemModel3.address), int(mainItemModel2.address));
        }
        Pointer<CMainItemModel>(n + self.address)->states[0] = -1;
        Element(CMainItemModel, cashes, uint32_t(n2)) = -1;
    }

    // CMainItemModel::SetHandModel(int): it calls CMainItemModel::GetFreeModelNo, CFrame::SetPosition,
    // CFrame::SetRotation, printf.
    DC_FUNCTION(0x1d4820, "SetHandModel__14CMainItemModelFi", int, CMainItemModel_SetHandModel, (int self, int a1))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        if (freeModelNo == -1)
            return -1;
        int n = freeModelNo << 2;
        Pointer<CMainItemModel>(n + self)->states[0] = 1;
        int n2 = self + freeModelNo * 608 + 208;
        CFrame_SetPosition2(n2, 0.0f, 0.0f, 0.0f);
        CFrame_SetRotation(n2, asFloat(*Pointer<uint32_t>(0x2a18b8)), 0.0f, 0.0f);
        Pointer<CMainItemModel> mainItemModel2((a1 << 2) + self);
        Pointer<CMainItemModel>(n + self)->cashes[0] = mainItemModel2->cashes[0];
        int n3 = (mainItemModel2->cashes[0] << 2) + self;
        ++*Pointer<uint32_t>(n3 + 48);
        printf(int(0x29cea0), freeModelNo, int(*Pointer<uint32_t>((mainItemModel2->cashes[0] << 2) + self + 48)));
        return freeModelNo;
    }
}
