// CStockItem, the save data's stock (save_data + 0x7FF8): items, weapons and attachments kept in town.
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

    // void CStockItem::Initialize(): the stock cleared.
    DC_FUNCTION(0x23f590, "Initialize__10CStockItemFv", void, CStockItem_Initialize, (int self))
    {
        memset(self, 0, 120);
        memset(self + 120, 0, 120);
        memset(self + 240, 0, 7440);
        memset(self + 7680, 0, 960);
    }

    // int CStockItem::SearchSpace(int, int): a free place of a kind.
    DC_FUNCTION(0x23f600, "SearchSpace__10CStockItemFii", int, CStockItem_SearchSpace, (Pointer<AttachList> self, int a1, int a2))
    {
        if (a2 == 2)
        {
            int itemId = Pointer<AttachList>(a1 * 32 + self.address + 7680)->itemId;
            if (itemId < 81)
                return 0;
            return itemId;
        }
        if (a2 == 1)
        {
            int weaponId = Pointer<WeaponHave>(a1 * 248 + self.address + 240)->weaponId;
            if (weaponId >= 257)
                return weaponId;
            return 0;
        }
        if (a2)
            return 0;
        int items = Pointer<CStockItem>(self.address)->items[a1];
        if (items >= 132 && items < 256)
            return items;
        return 0;
    }

    // int CStockItem::GetNowModeSpace(int): the free places of a kind (SearchSpace).
    DC_FUNCTION(0x23ff90, "GetNowModeSpace__10CStockItemFi", int, CStockItem_GetNowModeSpace, (int self, int a1))
    {
        Frame<0x60> frame;
        Pointer<GetNowModeSpaceFrame> getNowModeSpaceFrame(frame + 0x0);
        Float mode2Places = asFloat(stockModeSpaces().mode2Places);
        copyBytes(AddressOf(getNowModeSpaceFrame, spaces[0]), 0x296038, 8);
        getNowModeSpaceFrame->spaces[2] = mode2Places.bits;
        for (int i = 0; turn(i < getNowModeSpaceFrame->spaces[a1]); i++)
        {
            if (!CStockItem_SearchSpace(self, i, a1))
                return i;
        }
        return -1;
    }

    // void CStockItem::SetItemToPos(int, short *, short *): an item put at a place.
    DC_FUNCTION(0x23f6c0, "SetItemToPos__10CStockItemFiPsPs", void, CStockItem_SetItemToPos, (Pointer<CStockItem> self, int a1, int a2, int a3))
    {
        int items = self->items[a1];
        self->items[a1] = *Pointer<uint16_t>(a2);
        *Pointer<uint16_t>(a2) = items;
        int counts = self->counts[a1];
        self->counts[a1] = *Pointer<uint16_t>(a3);
        *Pointer<uint16_t>(a3) = counts;
    }

    // void CStockItem::GetItemInfo(int, short *, short *): the item at a place.
    DC_FUNCTION(0x23f6f0, "GetItemInfo__10CStockItemFiPsPs", void, CStockItem_GetItemInfo, (Pointer<CStockItem> self, int a1, int a2, int a3))
    {
        *Pointer<uint16_t>(a2) = uint16_t(self->items[a1]);
        *Pointer<uint16_t>(a3) = uint16_t(self->counts[a1]);
    }

    // void CStockItem::SetWepToPos(int, WEAPON_HAVE *): a weapon put at a place.
    DC_FUNCTION(0x23f710, "SetWepToPos__10CStockItemFiP11WEAPON_HAVE", void, CStockItem_SetWepToPos, (int self, int a1, int a2))
    {
        Frame<0x130> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        int n = self + a1 * 248 + 240;
        memcpy(bytes, n, 248);
        memcpy(n, a2, 248);
        memcpy(a2, bytes, 248);
    }

    // WEAPON_HAVE *CStockItem::GetWeaponInfo(int, WEAPON_HAVE *): the weapon at a place, copied.
    DC_FUNCTION(0x23f790, "GetWeaponInfo__10CStockItemFiP11WEAPON_HAVE", void, CStockItem_GetWeaponInfo, (int self, int a1, int a2))
    {
        memcpy(a2, self + a1 * 248 + 240, 248);
    }

    // void CStockItem::SetAttachToPos(int, ATTACH_LIST *): an attachment put at a place.
    DC_FUNCTION(0x23f7d0, "SetAttachToPos__10CStockItemFiP11ATTACH_LIST", void, CStockItem_SetAttachToPos, (int self, int a1, int a2))
    {
        Frame<0x50> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        int n = self + (a1 << 5) + 7680;
        memcpy(bytes, n, 32);
        memcpy(n, a2, 32);
        memcpy(a2, bytes, 32);
    }

    // ATTACH_LIST *CStockItem::GetAttachInfo(int, ATTACH_LIST *): the attachment at a place, copied.
    DC_FUNCTION(0x23f850, "GetAttachInfo__10CStockItemFiP11ATTACH_LIST", void, CStockItem_GetAttachInfo, (int self, int a1, int a2))
    {
        memcpy(a2, self + (a1 << 5) + 7680, 32);
    }

    // int CStockItem::SearchItem(int): an item's place in the stock (printed if none).
    DC_FUNCTION(0x23f890, "SearchItem__10CStockItemFi", int, CStockItem_SearchItem, (Pointer<AttachList> self, int a1))
    {
        if (a1 < 81)
            return 0;
        int n = 0;
        if ((a1 <= 0 || a1 >= 81) && a1 < 257)
        {
            if (a1 >= 81 && a1 < 132)
            {
                for (int i = 0; turn(i < 30); i++)
                {
                    if (Pointer<AttachList>(i * 32 + self.address + 7680)->itemId == a1)
                    {
                        n = 1;
                        break;
                    }
                }
            }
            else if (a1 >= 132 && a1 < 256)
            {
                for (int i = 0; turn(i < 60); i++)
                {
                    if (a1 == Pointer<CStockItem>(self.address)->items[i])
                    {
                        n = 1;
                        break;
                    }
                }
            }
        }
        else
        {
            for (int i = 0; turn(i < 30); i++)
            {
                if (Pointer<WeaponHave>(i * 248 + self.address + 240)->weaponId == a1)
                {
                    n = 1;
                    break;
                }
            }
        }
        if (n)
            printf(0x29fc00 /* "itemNo [%d]  is exist!\n" */, a1);
        else
            printf(0x29fc20 /* "itemNo [%d]  is none!\n" */, a1);
        return n;
    }

    // int GetNowItemNum(short, ITEM_PACK *): how many of an item a pack holds.
    DC_FUNCTION(0x232130, "GetNowItemNum__FsP9ITEM_PACK", int, GetNowItemNum, (int a0, Pointer<ItemPack> a1))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < a1->size); i2++)
        {
            if (a1->items[i2] == int16_t(a0))
                i++;
        }
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (a1->slotItems[i2] == int16_t(a0))
                i += a1->slotCounts[i2];
        }
        return i;
    }

    // void WepDataListToHaveCopy(int, WEAPON_HAVE *): a weapon made from its data list entry (a weapon got).
    DC_FUNCTION(0x232490, "WepDataListToHaveCopy__FiP11WEAPON_HAVE", void, WepDataListToHaveCopy, (int a0, Pointer<WeaponHave> a1))
    {
        int i = a0;
        if (!a1)
            return;
        if (i <= 0)
            return;
        if (i < 81)
            i += 256;
        Pointer<WeaponData> weaponData(GetWeaponData(i));
        memset(a1, 0, 248);
        a1->weaponId = i;
        a1->attack = uint16_t(weaponData->attack);
        a1->endurance = uint16_t(weaponData->endurance);
        a1->speed = uint16_t(weaponData->speed);
        a1->magic = uint16_t(weaponData->magic);
        a1->maxWhp = uint16_t(weaponData->maxWhp);
        a1->whp = Float(a1->maxWhp);
        int n = 5;
        int n2 = 0;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<WeaponHave>(i2 + a1.address)->elementValues[0] = weaponData->elementValues[i2];
            int elementValues = Pointer<WeaponHave>(i2 + a1.address)->elementValues[0];
            if (n2 < elementValues)
            {
                n2 = elementValues;
                n = i2;
            }
        }
        a1->element = n;
        for (int i2 = 0; turn(i2 < 10); i2++)
            Pointer<WeaponHave>(i2 + a1.address)->vsValues[0] = uint16_t(weaponData->vsValues[i2]);
        a1->statusFlags = uint16_t(weaponData->statusFlags);
        if (IsDefaultWeapon(a1->weaponId) >= 0)
            return;
        int n3 = rand() % 1000;
        if (n3 >= 1000)
            return;
        if (n3 < 10)
            a1->statusFlags |= 512;
        if (n3 < 990)
            return;
        a1->statusFlags |= 256;
    }

    // void PlusAttachmentVolume(ATTACH_LIST *, ATTACH_LIST *, float): an attachment's values added to another's,
    // scaled.
    DC_FUNCTION(0x225810, "PlusAttachmentVolume__FP11ATTACH_LISTP11ATTACH_LISTf", void, PlusAttachmentVolume, (Pointer<AttachList> a0, Pointer<AttachList> a1, Float a2))
    {
        for (int i = 0; turn(i < 4); i++)
            a0->values[i] = fptosi(Float(a0->values[i]) + Float(a1->values[i]) * a2);
        for (int i = 0; turn(i < 5); i++)
            Pointer<AttachList>(i + a0.address)->elements[0] = fptosi(Float(Pointer<AttachList>(i + a0.address)->elements[0]) + Float(a1->elements[i]) * a2);
        for (int i = 0; turn(i < 10); i++)
            Pointer<AttachList>(i + a0.address)->vsValues[0] = fptosi(Float(Pointer<AttachList>(i + a0.address)->vsValues[0]) + Float(a1->vsValues[i]) * a2);
    }

    // TransWepNoNewToOld(int): it calls printf.
    DC_FUNCTION(0x2256e0, "TransWepNoNewToOld__Fi", int, TransWepNoNewToOld, (int a0))
    {
        int i = a0;
        printf(0x29ee10 /* "newitemno is %d\n" */, i);
        int n = i < 257;
        if (!n)
        {
            if (!n && i < 278)
                i -= 256;
            else if (i >= 299 && i < 311)
                i -= 278;
            else if (i >= 314 && i < 327)
                i -= 281;
            else if (i >= 331 && i < 343)
                i -= 285;
            else if (i >= 347 && i < 359)
                i -= 289;
            else if (i >= 363 && i < 374)
                i -= 293;
        }
        printf(0x29ee30 /* "olditemno is %d\n" */, i);
        return i;
    }

    // DeleteItemAfterUseItem(short, ITEM_PACK *): a leaf (no calls).
    DC_FUNCTION(0x2321c0, "DeleteItemAfterUseItem__FsP9ITEM_PACK", void, DeleteItemAfterUseItem, (int a0, Pointer<ItemPack> a1))
    {
        int n = 0;
        for (int i = 0; turn(i < a1->size); i++)
        {
            if (a1->items[i] == int16_t(a0))
            {
                a1->items[i] = -1;
                n = 1;
                break;
            }
        }
        if (n)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            if (a1->slotItems[i] == int16_t(a0))
                break;
            i++;
        }
        a1->slotCounts[i]--;
        if (a1->slotCounts[i] > 0)
            return;
        a1->slotItems[i] = -1;
    }

    // AttachDataListToHaveCopy(int, ATTACH_LIST *): it calls GetAttachData, memcpy.
    DC_FUNCTION(0x232650, "AttachDataListToHaveCopy__FiP11ATTACH_LIST", void, AttachDataListToHaveCopy, (int a0, int a1))
    {
        if (a0 < 81)
            return;
        if (a0 >= 132)
            return;
        if (!a1)
            return;
        memcpy(a1, GetAttachData(a0), 32);
    }

    // ItemDataToHaveCopy(int): it calls GetItemData, rand, printf.
    DC_FUNCTION(0x2326c0, "ItemDataToHaveCopy__Fi", int, ItemDataToHaveCopy, (int a0))
    {
        if (a0 < 132 || a0 >= 257)
            return 0;
        Pointer<UseItemData> itemData(GetItemData(a0));
        if (!itemData)
            return -1;
        int amounts = itemData->amounts[0];
        if (a0 == 235)
        {
            int i = rand() % 360;
            if (i < 180)
                i += 180;
            amounts = i * 60;
        }
        if (a0 >= 132 && a0 < 136)
            amounts = rand() % 5 + 3;
        printf(0x29f258 /* "vol = %d\n" */, amounts);
        return amounts;
    }

    // DrawFullSizePicture(CTexture *, int, int, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x2327d0, "DrawFullSizePicture__FP8CTextureiii", void, DrawFullSizePicture, (int a0, int a1, int a2, int a3))
    {
        if (!a0)
            return;
        int h = menuDispRc().h;
        int w = menuDispRc().w;
        DrawMenu2DSprite(a0, Rect(a1, a2, w, h), g_MenuDispRc, a3);
    }

    // EastKingTextureEnter(): it calls ReadBGSync, SndBgmSyncBG, GetReadBGFile, sprintf, GetPackFile,
    // CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpTextureList, CTextureManager::LoadTextureBlockEX and
    // others.
    DC_FUNCTION(0x232830, "EastKingTextureEnter__Fv", void, EastKingTextureEnter, ())
    {
        Frame<0xb0> frame;
        Pointer<EastKingTextureEnterFrame> eastKingTextureEnterFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x3c);
        Pointer<char> text(frame + 0x60);
        World &w = world();
        if (w.eastKing.ready)
            return;
        if (ReadBGSync())
            return;
        if (SndBgmSyncBG())
            return;
        copyBlock(textureFileEntry, 0x295660, 36, 16);
        int argument = w.eastKing.argument;
        textureFileEntry->slot = argument;
        textureFileEntry2->slot = argument;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        copyBlock(text, 0x295690 /* "st.img" */, 64, 16);
        sprintf(text, text, w.eastKing.which);
        textureFileEntry2->name = GetPackFile2(readBGFile->data, text, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.eastKing.argument);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        int n = w.eastKing.buffer + ((readBGFile->size >> 4) << 4) + 16;
        int packFile2 = GetPackFile2(readBGFile->data, 0x29f288 /* "eastking.bin" */, 0);
        eastKingMsgCls().cols = 70;
        eastKingMsgCls().rows = 10;
        eastKingMsgCls().lineCount = 0;
        eastKingMsgCls().textWidthPx = 0;
        eastKingMsgCls().textHeightPx = 0;
        eastKingMsgCls().fade = 0.0f;
        eastKingMsgCls().fadeIn = 1;
        eastKingMsgCls().textSpeed = eastKingMsgCls().textSpeedNormal;
        eastKingMsgCls().pageEnd = 0;
        eastKingMsgCls().shownChars = 0.0f;
        eastKingMsgCls().entriesDone = 0;
        eastKingMsgCls().pageStart = 0;
        eastKingMsgCls().pageLast = 0;
        ClsMes_InitMesWinTbl(EastKingMsgCls);
        eastKingMsgCls().clutDefault = eastKingMsgCls().clutNow;
        eastKingMsgCls().waitFrames = 0;
        eastKingMsgCls().pageFrames = 0;
        eastKingMsgCls().pageAutoFrames = 0;
        eastKingMsgCls().mesId = -1;
        eastKingMsgCls().alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            EastKingMsgCls->textVars[i] = -1;
        for (int i = 0; turn(i < 8); i++)
            EastKingMsgCls->numbers[i] = 0;
        eastKingMsgCls().number = 0;
        eastKingMsgCls().numberSigned = 0;
        eastKingMsgCls().numberZero = 1;
        eastKingMsgCls().numberNarrow = 0;
        eastKingMsgCls().extraW = -1;
        eastKingMsgCls().extraH = -1;
        eastKingMsgCls().cursorLine = -1;
        eastKingMsgCls().cursorY = 0;
        eastKingMsgCls().cursorOnly = 0;
        for (int i = 0; turn(i < 10); i++)
        {
            EastKingMsgCls->lines[i].x = -1;
            EastKingMsgCls->lines[i].y = -1;
        }
        ClsMes_SetMesFukidashi(EastKingMsgCls, 4);
        int n2 = int16_t(*Pointer<uint16_t>(0x2a21bc));
        int n3 = *Pointer<uint8_t>(0x2a21be);
        *Pointer<uint32_t>(frame + 0xa8) = *Pointer<uint32_t>(0x2a21b8);
        *Pointer<uint16_t>(int(AddressOf(eastKingTextureEnterFrame, langCellWs[4]).address)) = n2;
        eastKingTextureEnterFrame->langCellWs[6] = n3;
        int menuLangFlag = GetMenuLangFlag();
        eastKingMsgCls().cellW = Pointer<EastKingTextureEnterFrame>(menuLangFlag + bytes.address)->langCellWs[0];
        eastKingMsgCls().cellH = 22;
        eastKingMsgCls().maxCols = 30;
        eastKingMsgCls().textSpeed = 0.0f;
        eastKingMsgCls().textSpeedNormal = 0.0f;
        eastKingMsgCls().centerText = 1;
        eastKingMsgCls().fontTexture = 26;
        eastKingMsgCls().glyphBuf = n;
        ClsMes_SetBuff(EastKingMsgCls, packFile2);
        eastKingMsgCls().mesId = -1;
        eastKingMsgCls().word2C = 16;
        eastKingMsgCls().word30 = 16;
        eastKingMsgCls().endCursor = 1;
        w.eastKing.ready = 1;
        w.eastKingMsg.shown = 1;
        SndBgmPlay(0);
    }

    // GetActCnt(): it calls rand.
    DC_FUNCTION(0x2400e0, "GetActCnt__Fv", int, GetActCnt, ())
    {
        return rand() % 100 + 20;
    }

    // GetActCnt2(): it calls rand.
    DC_FUNCTION(0x240130, "GetActCnt2__Fv", int, GetActCnt2, ())
    {
        return rand() % 30 + 20;
    }

    // CFish::FindFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240180, "FindFood__5CFishFv", int, CFish_FindFood, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        if (int(self->foodKind) < 0)
            return 0;
        CFish_GetPosition(self, vector);
        if (self->foodRange <= 0.0f)
            return 0;
        Float distVector2 = DistVector2(AddressOf(self, foodPosX), vector);
        if (distVector2 > self->foodRange)
            return 0;
        int rand_check2 = rand_check(0.3f * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int n = 1;
        if (!rand_check2)
            n = 0;
        return n;
    }

    // CFish::EatFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240250, "EatFood__5CFishFv", int, CFish_EatFood, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        CFish_GetPosition(self, vector);
        if (self->foodRange <= 0.0f)
            return 0;
        if (DistVector2(AddressOf(self, foodPosX), vector) > 1.0f)
            return 0;
        int rand_check2 = rand_check(0.5f * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int n = 1;
        if (!rand_check2)
            n = 0;
        return n;
    }

    // CFish::BiteHook(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240310, "BiteHook__5CFishFv", int, CFish_BiteHook, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        CFish_GetPosition(self, vector);
        if (self->foodRange <= 0.0f)
            return 0;
        if (DistVector2(AddressOf(self, foodPosX), vector) > 1.0f)
            return 0;
        int rand_check2 = rand_check(0.5f * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int n = 1;
        if (!rand_check2)
            n = 0;
        return n;
    }

    // CFish::LeaveFood(): it calls rand_check.
    DC_FUNCTION(0x2403d0, "LeaveFood__5CFishFv", int, CFish_LeaveFood, (Pointer<CFish> self))
    {
        if (int(self->foodKind) < 0)
            return 1;
        int rand_check2 = rand_check.from(0x2403fc)(0.1f);
        int n = 1;
        if (!rand_check2)
            n = 0;
        return n;
    }

    // CFish::LeaveHook(): it calls rand_check.
    DC_FUNCTION(0x240420, "LeaveHook__5CFishFv", int, CFish_LeaveHook, (Pointer<CFish> self))
    {
        if (int(self->foodKind) < 0)
            return 1;
        int rand_check2 = rand_check.from(0x24044c)(0.1f);
        int n = 1;
        if (!rand_check2)
            n = 0;
        return n;
    }

    // CFish::SetCPoly(CCPoly *, int): a leaf (no calls).
    DC_FUNCTION(0x240470, "SetCPoly__5CFishFP6CCPolyi", void, CFish_SetCPoly, (Pointer<CFish> self, int a1, int a2))
    {
        self->cpoly = a1;
        self->cpolyCount = a2;
    }

    // rand_check(float): it calls rand, fptosi.
    DC_FUNCTION(0x240050, "rand_check__Ff", int, rand_check, (Float a0))
    {
        int rand2 = rand();
        Float f2 = 1000.0f * a0;
        fptosi(f2);
        if (rand2 % 1000 >= fptosi(f2))
            return 0;
        return 1;
    }

    // CFish::Step(): it calls CFish::GetPosition, GetActCnt2, CFish::FindFood, CFish::EatFood, CFish::LeaveFood,
    // CFish::BiteHook, CFish::LeaveHook, rand and others.
    DC_FUNCTION(0x240480, "Step__5CFishFv", void, CFish_Step, (Pointer<CFish> self))
    {
        Frame<0x50c0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        Pointer<FVector> vector4(frame + 0x70);
        Pointer<FVector> vector5(frame + 0x80);
        Pointer<uint8_t> bytes(frame + 0x90);
        Pointer<BoxCorners> boxCorners(frame + 0x5090);
        Pointer<FVector> vector6(frame + 0x50b0);
        if (self->kind >= 0)
        {
            Float f2 = 0.05f;
            Float f3 = 0.01f;
            CFish_GetPosition(self, vector);
            if (self->stateTimer < 0 || self->state == -1)
            {
                self->stateTimer = GetActCnt2();
                int state = self->state;
                if (state == 9)
                    self->state = -1;
                else if (state == 8)
                {
                    self->state = 9;
                    self->stateTimer = self->stateTimer << 1;
                }
                else if (state == 7)
                {
                    if (CFish_BiteHook(self))
                        self->state = 8;
                    if (CFish_LeaveHook(self))
                        self->state = 9;
                }
                else if (state != 6)
                {
                    if (state == -1 && CFish_FindFood(self))
                        self->state = 6;
                }
                else
                {
                    if (CFish_EatFood(self))
                        self->state = 7;
                    if (CFish_LeaveFood(self))
                    {
                        self->state = 9;
                        self->stateTimer = self->stateTimer >> 1;
                    }
                }
            }
            if (self->moveTimer <= 0)
            {
                if (self->moveMode == -1)
                    self->moveMode = 1;
                else
                {
                    int rand2 = rand();
                    int i = rand2 & 1;
                    if (rand2 < 0 && i)
                        i -= 2;
                    self->moveMode = i;
                }
                self->moveTimer = GetActCnt();
                self->targetSpeed = 0.0f;
                if (self->moveMode)
                {
                    Float f4 = 6.2831855f * (Float(rand()) / 2.1474836e+09f);
                    self->targetRotY = f4;
                    self->targetRotY = AngleLimit(f4);
                    self->moveTimer += 30;
                    self->targetSpeed = 0.2f + 0.5f * Float(rand()) / 2.1474836e+09f;
                }
            }
            if (self->state == 6)
            {
                self->targetRotY = atan2f(self->foodPosX - vector->x, self->foodPosZ - vector->z);
                self->targetSpeed = 0.1f;
                if (DistVector2(AddressOf(self, foodPosX), vector) < 1.0f)
                    self->targetSpeed = 0.0f;
            }
            if (self->state == 7)
            {
                self->targetRotY = atan2f(self->foodPosX - vector->x, self->foodPosZ - vector->z);
                self->targetSpeed = 0.0f;
            }
            if (self->state == 8)
            {
                Float atan2f2 = atan2f(self->foodPosX - vector->x, self->foodPosZ - vector->z);
                Float f4 = atan2f2 + 0.2f * (Float(rand()) / 2.1474836e+09f);
                self->targetRotY = f4;
                self->targetRotY = AngleLimit(f4);
                self->targetSpeed = 0.0f;
            }
            if (self->state == 11)
            {
                Float f4 = 6.2831855f * (Float(rand()) / 2.1474836e+09f);
                self->targetRotY = f4;
                self->targetRotY = AngleLimit(f4);
                self->targetSpeed = 0.5f;
                f2 *= 2.0f;
                f3 *= 2.0f;
            }
            if (self->state == 9)
            {
                Float atan2f2 = atan2f(self->foodPosX - vector->x, self->foodPosZ - vector->z);
                self->targetRotY = atan2f2;
                self->targetRotY = AngleLimit(atan2f2 - 3.1415927f);
                self->targetSpeed = 0.5f;
            }
            self->moveTimer--;
            self->stateTimer--;
            CFish_GetRotation(self, vector2);
            vector2->z = 0.0f;
            vector2->x = 0.0f;
            vector2->y = AngleInterpolate(vector2->y, self->targetRotY, f2, 0);
            CFish_SetRotation(self, vector2);
            Float speed2 = self->speed;
            if (speed2 < self->targetSpeed)
            {
                Float f4 = speed2 + f3;
                self->speed = f4;
                Float targetSpeed = self->targetSpeed;
                if (f4 > targetSpeed)
                    self->speed = targetSpeed;
            }
            Float speed3 = self->speed;
            if (speed3 > self->targetSpeed)
            {
                Float f4 = speed3 - f3;
                self->speed = f4;
                Float targetSpeed = self->targetSpeed;
                if (f4 < targetSpeed)
                    self->speed = targetSpeed;
            }
            Float sinf2 = sinf(vector2->y);
            vector3->x = self->speed * sinf2;
            vector3->y = 0.0f;
            Float cosf2 = cosf(vector2->y);
            vector3->z = self->speed * cosf2;
            vector3->w = 0.0f;
            int moveMode = self->moveMode;
            if (moveMode != 2)
            {
                if (moveMode != 1)
                {
                    if (!moveMode)
                        CFish_SetMotion(self, 6, 0);
                }
                else
                    CFish_SetMotion(self, 0, 0);
            }
            else
                CFish_SetMotion(self, 1, 0);
            int state = self->state;
            if (state == 8 || state == 11)
                CFish_SetMotion(self, 1, 0);
            Float secondModelScale = self->secondModelScale;
            callAt<void>(self->secondModelVtable->setScaleXyz, AddressOf(self, gapD0C[1348]), Float(secondModelScale), Float(secondModelScale), Float(secondModelScale));
            Float firstModelScale = self->firstModelScale;
            callAt<void>(self->firstModelVtable->setScaleXyz, AddressOf(self, gap09C[4]), Float(firstModelScale), Float(firstModelScale), Float(firstModelScale));
            if (self->useSecondModel)
                callAt<void>(self->secondModelVtable->step, AddressOf(self, gapD0C[1348]));
            else
                callAt<void>(self->firstModelVtable->step, AddressOf(self, gap09C[4]));
            CFish_GetPosition(self, vector);
            sceVu0AddVector(vector4, vector, vector3);
            if (self->cpoly)
            {
                Float x4 = vector->x;
                boxCorners->maxX = 10.0f + x4;
                Float y4 = vector->y;
                boxCorners->maxY = 10.0f + y4;
                Float z = vector->z;
                boxCorners->maxZ = z;
                boxCorners->minX = x4 - 10.0f;
                boxCorners->minY = y4;
                boxCorners->minZ = z - 10.0f;
                int pickUpNearPoly = PickUpNearPoly(bytes, boxCorners, self->cpoly, self->cpolyCount);
                if (CheckHit(bytes, pickUpNearPoly, vector, vector4, vector5, 0, 0) < 0)
                    CFish_SetPosition(self, vector4);
                CFish_GetPosition(self, vector);
                CheckWidth(bytes, pickUpNearPoly, vector, 2.0f * self->secondModelScale, vector4, 0);
                CFish_SetPosition(self, vector4);
            }
            if (self->moveMode == 10)
            {
                copyBytes(vector6, 0x296560, 16);
                CFish_SetPosition(self, vector6);
                CFish_SetRotation(self, vector6);
            }
        }
    }
}
