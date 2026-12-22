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
    DC_FUNCTION(0x23f590, "Initialize__10CStockItemFv", void, CStockItem_Initialize, (Pointer<CStockItem> self))
    {
        memset(self, 0, 120);
        memset(AddressOf(self, counts[0]), 0, 120);
        memset(AddressOf(self, weapons[0]), 0, 7440);
        memset(AddressOf(self, attachments[0]), 0, 960);
    }

    // int CStockItem::SearchSpace(int, int): a free place of a kind.
    DC_FUNCTION(0x23f600, "SearchSpace__10CStockItemFii", int, CStockItem_SearchSpace, (Pointer<CStockItem> self, int attachment, int bagTab))
    {
        if (bagTab == 2)
        {
            int itemId = self->attachments[attachment].itemId;
            if (itemId < 81)
                return 0;
            return itemId;
        }
        if (bagTab == 1)
        {
            int weaponId = self->weapons[attachment].weaponId;
            if (weaponId >= 257)
                return weaponId;
            return 0;
        }
        if (bagTab)
            return 0;
        int items = self->items[attachment];
        if (items >= 132 && items < 256)
            return items;
        return 0;
    }

    // int CStockItem::GetNowModeSpace(int): the free places of a kind (SearchSpace).
    DC_FUNCTION(0x23ff90, "GetNowModeSpace__10CStockItemFi", int, CStockItem_GetNowModeSpace, (Pointer<CStockItem> self, int space))
    {
        Frame<0x60> frame;
        Pointer<GetNowModeSpaceFrame> getNowModeSpaceFrame(frame + 0x0);
        Float mode2Places = asFloat(stockModeSpaces().mode2Places);
        copyBytes(AddressOf(getNowModeSpaceFrame, spaces[0]), 0x296038, 8);
        getNowModeSpaceFrame->spaces[2] = mode2Places.bits;
        for (int spaces = 0; turn(spaces < getNowModeSpaceFrame->spaces[space]); spaces++)
        {
            if (!CStockItem_SearchSpace(self, spaces, space))
                return spaces;
        }
        return -1;
    }

    // void CStockItem::SetItemToPos(int, short *, short *): an item put at a place.
    DC_FUNCTION(0x23f6c0, "SetItemToPos__10CStockItemFiPsPs", void, CStockItem_SetItemToPos, (Pointer<CStockItem> self, int count2, Pointer<int16_t> a2, Pointer<int16_t> a3))
    {
        int items = self->items[count2];
        self->items[count2] = uint16_t(*a2);
        *a2 = items;
        int counts = self->counts[count2];
        self->counts[count2] = uint16_t(*a3);
        *a3 = counts;
    }

    // void CStockItem::GetItemInfo(int, short *, short *): the item at a place.
    DC_FUNCTION(0x23f6f0, "GetItemInfo__10CStockItemFiPsPs", void, CStockItem_GetItemInfo, (Pointer<CStockItem> self, int count2, Pointer<int16_t> out, Pointer<int16_t> out2))
    {
        *out = uint16_t(self->items[count2]);
        *out2 = uint16_t(self->counts[count2]);
    }

    // void CStockItem::SetWepToPos(int, WEAPON_HAVE *): a weapon put at a place.
    DC_FUNCTION(0x23f710, "SetWepToPos__10CStockItemFiP11WEAPON_HAVE", void, CStockItem_SetWepToPos, (Pointer<CStockItem> self, int cursor, Pointer<WeaponHave> weaponHave))
    {
        Frame<0x130> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        Pointer<WeaponHave> weaponHave2 = AddressOf(self, weapons[cursor]);
        memcpy(bytes, weaponHave2, 248);
        memcpy(weaponHave2, weaponHave, 248);
        memcpy(weaponHave, bytes, 248);
    }

    // WEAPON_HAVE *CStockItem::GetWeaponInfo(int, WEAPON_HAVE *): the weapon at a place, copied.
    DC_FUNCTION(0x23f790, "GetWeaponInfo__10CStockItemFiP11WEAPON_HAVE", void, CStockItem_GetWeaponInfo, (Pointer<CStockItem> self, int cursor, Pointer<WeaponHave> weaponHave))
    {
        memcpy(weaponHave, AddressOf(self, weapons[cursor]), 248);
    }

    // void CStockItem::SetAttachToPos(int, ATTACH_LIST *): an attachment put at a place.
    DC_FUNCTION(0x23f7d0, "SetAttachToPos__10CStockItemFiP11ATTACH_LIST", void, CStockItem_SetAttachToPos, (Pointer<CStockItem> self, int cursor, Pointer<AttachList> attachList))
    {
        Frame<0x50> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        Pointer<AttachList> attachList2 = AddressOf(self, attachments[cursor]);
        memcpy(bytes, attachList2, 32);
        memcpy(attachList2, attachList, 32);
        memcpy(attachList, bytes, 32);
    }

    // ATTACH_LIST *CStockItem::GetAttachInfo(int, ATTACH_LIST *): the attachment at a place, copied.
    DC_FUNCTION(0x23f850, "GetAttachInfo__10CStockItemFiP11ATTACH_LIST", void, CStockItem_GetAttachInfo, (Pointer<CStockItem> self, int cursor, Pointer<AttachList> attachList))
    {
        memcpy(attachList, AddressOf(self, attachments[cursor]), 32);
    }

    // int CStockItem::SearchItem(int): an item's place in the stock (printed if none).
    DC_FUNCTION(0x23f890, "SearchItem__10CStockItemFi", int, CStockItem_SearchItem, (Pointer<CStockItem> self, int itemId))
    {
        if (itemId < 81)
            return 0;
        int flag = 0;
        if ((itemId <= 0 || itemId >= 81) && itemId < 257)
        {
            if (itemId >= 81 && itemId < 132)
            {
                for (int attachment = 0; turn(attachment < 30); attachment++)
                {
                    if (self->attachments[attachment].itemId == itemId)
                    {
                        flag = 1;
                        break;
                    }
                }
            }
            else if (itemId >= 132 && itemId < 256)
            {
                for (int item = 0; turn(item < 60); item++)
                {
                    if (itemId == self->items[item])
                    {
                        flag = 1;
                        break;
                    }
                }
            }
        }
        else
        {
            for (int weapon = 0; turn(weapon < 30); weapon++)
            {
                if (self->weapons[weapon].weaponId == itemId)
                {
                    flag = 1;
                    break;
                }
            }
        }
        if (flag)
            printf(0x29fc00 /* "itemNo [%d]  is exist!\n" */, itemId);
        else
            printf(0x29fc20 /* "itemNo [%d]  is none!\n" */, itemId);
        return flag;
    }

    // int GetNowItemNum(short, ITEM_PACK *): how many of an item a pack holds.
    DC_FUNCTION(0x232130, "GetNowItemNum__FsP9ITEM_PACK", int, GetNowItemNum, (int items, Pointer<ItemPack> itemPack))
    {
        int i = 0;
        for (int item = 0; turn(item < itemPack->size); item++)
        {
            if (itemPack->items[item] == int16_t(items))
                i++;
        }
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
        {
            if (itemPack->slotItems[slotCount] == int16_t(items))
                i += itemPack->slotCounts[slotCount];
        }
        return i;
    }

    // void WepDataListToHaveCopy(int, WEAPON_HAVE *): a weapon made from its data list entry (a weapon got).
    DC_FUNCTION(0x232490, "WepDataListToHaveCopy__FiP11WEAPON_HAVE", void, WepDataListToHaveCopy, (int weaponId, Pointer<WeaponHave> weaponHave))
    {
        int weaponId2 = weaponId;
        if (!weaponHave)
            return;
        if (weaponId2 <= 0)
            return;
        if (weaponId2 < 81)
            weaponId2 += 256;
        Pointer<WeaponData> weaponData = GetWeaponData(weaponId2);
        memset(weaponHave, 0, 248);
        weaponHave->weaponId = weaponId2;
        weaponHave->attack = uint16_t(weaponData->attack);
        weaponHave->endurance = uint16_t(weaponData->endurance);
        weaponHave->speed = uint16_t(weaponData->speed);
        weaponHave->magic = uint16_t(weaponData->magic);
        weaponHave->maxWhp = uint16_t(weaponData->maxWhp);
        weaponHave->whp = Float(weaponHave->maxWhp);
        int element = 5;
        int n = 0;
        for (int elementValue = 0; turn(elementValue < 5); elementValue++)
        {
            weaponHave->elementValues[elementValue] = uint16_t(weaponData->elementValues[elementValue]);
            int elementValues = weaponHave->elementValues[elementValue];
            if (n < elementValues)
            {
                n = elementValues;
                element = elementValue;
            }
        }
        weaponHave->element = element;
        for (int vsValue = 0; turn(vsValue < 10); vsValue++)
            weaponHave->vsValues[vsValue] = uint16_t(weaponData->vsValues[vsValue]);
        weaponHave->statusFlags = uint16_t(weaponData->statusFlags);
        if (IsDefaultWeapon(weaponHave->weaponId) >= 0)
            return;
        int n2 = rand() % 1000;
        if (n2 >= 1000)
            return;
        if (n2 < 10)
            weaponHave->statusFlags |= 512;
        if (n2 < 990)
            return;
        weaponHave->statusFlags |= 256;
    }

    // void PlusAttachmentVolume(ATTACH_LIST *, ATTACH_LIST *, float): an attachment's values added to another's,
    // scaled.
    DC_FUNCTION(0x225810, "PlusAttachmentVolume__FP11ATTACH_LISTP11ATTACH_LISTf", void, PlusAttachmentVolume, (Pointer<AttachList> attachList, Pointer<AttachList> attachList2, Float a2))
    {
        for (int i = 0; turn(i < 4); i++)
            attachList->values[i] = fptosi(Float(attachList->values[i]) + Float(attachList2->values[i]) * a2);
        for (int element = 0; turn(element < 5); element++)
            attachList->elements[element] = fptosi(Float(attachList->elements[element]) + Float(attachList2->elements[element]) * a2);
        for (int vsValue = 0; turn(vsValue < 10); vsValue++)
            attachList->vsValues[vsValue] = fptosi(Float(attachList->vsValues[vsValue]) + Float(attachList2->vsValues[vsValue]) * a2);
    }

    // TransWepNoNewToOld(int): it calls printf.
    DC_FUNCTION(0x2256e0, "TransWepNoNewToOld__Fi", int, TransWepNoNewToOld, (int weaponId))
    {
        int i = weaponId;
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
    DC_FUNCTION(0x2321c0, "DeleteItemAfterUseItem__FsP9ITEM_PACK", void, DeleteItemAfterUseItem, (int items, Pointer<ItemPack> itemPack))
    {
        for (int item = 0; turn(item < itemPack->size); item++)
        {
            if (itemPack->items[item] == int16_t(items))
            {
                itemPack->items[item] = -1;
                return;
            }
        }
        int slotCount = 0;
        for (;;)
        {
            if (slotCount >= 3)
                return;
            loopTurned();
            if (itemPack->slotItems[slotCount] == int16_t(items))
                break;
            slotCount++;
        }
        itemPack->slotCounts[slotCount]--;
        if (itemPack->slotCounts[slotCount] > 0)
            return;
        itemPack->slotItems[slotCount] = -1;
    }

    // AttachDataListToHaveCopy(int, ATTACH_LIST *): it calls GetAttachData, memcpy.
    DC_FUNCTION(0x232650, "AttachDataListToHaveCopy__FiP11ATTACH_LIST", void, AttachDataListToHaveCopy, (int item, Pointer<AttachList> attachList))
    {
        if (item < 81)
            return;
        if (item >= 132)
            return;
        if (!attachList)
            return;
        memcpy(attachList, GetAttachData(item), 32);
    }

    // ItemDataToHaveCopy(int): it calls GetItemData, rand, printf.
    DC_FUNCTION(0x2326c0, "ItemDataToHaveCopy__Fi", int, ItemDataToHaveCopy, (int item))
    {
        if (item < 132 || item >= 257)
            return 0;
        Pointer<UseItemData> itemData = GetItemData(item);
        if (!itemData)
            return -1;
        int amount = itemData->amounts[0];
        if (item == 235)
        {
            int i = rand() % 360;
            if (i < 180)
                i += 180;
            amount = i * 60;
        }
        if (item >= 132 && item < 136)
            amount = rand() % 5 + 3;
        printf(0x29f258 /* "vol = %d\n" */, amount);
        return amount;
    }

    // DrawFullSizePicture(CTexture *, int, int, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x2327d0, "DrawFullSizePicture__FP8CTextureiii", void, DrawFullSizePicture, (Pointer<CTexture> texture, int x, int y, int a3))
    {
        if (!texture)
            return;
        int h = menuDispRc().h;
        int w = menuDispRc().w;
        DrawMenu2DSprite(texture, Rect(x, y, w, h), g_MenuDispRc, a3);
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
        Pointer<char> packFile2(frame + 0x60);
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
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        copyBlock(packFile2, 0x295690 /* "st.img" */, 64, 16);
        sprintf(packFile2, packFile2, w.eastKing.which);
        textureFileEntry2->name = GetPackFile2(readBGFile->data, packFile2, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.eastKing.argument);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        int glyphBuf = w.eastKing.buffer + ((readBGFile->size >> 4) << 4) + 16;
        int packFile = GetPackFile2(readBGFile->data, 0x29f288 /* "eastking.bin" */, 0);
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
        for (int number = 0; turn(number < 8); number++)
            EastKingMsgCls->numbers[number] = 0;
        eastKingMsgCls().number = 0;
        eastKingMsgCls().numberSigned = 0;
        eastKingMsgCls().numberZero = 1;
        eastKingMsgCls().numberNarrow = 0;
        eastKingMsgCls().extraW = -1;
        eastKingMsgCls().extraH = -1;
        eastKingMsgCls().cursorLine = -1;
        eastKingMsgCls().cursorY = 0;
        eastKingMsgCls().cursorOnly = 0;
        for (int line = 0; turn(line < 10); line++)
        {
            EastKingMsgCls->lines[line].x = -1;
            EastKingMsgCls->lines[line].y = -1;
        }
        ClsMes_SetMesFukidashi(EastKingMsgCls, 4);
        int n = int16_t(*Pointer<uint16_t>(0x2a21bc));
        int langCellWs = *Pointer<uint8_t>(0x2a21be);
        *Pointer<uint32_t>(frame + 0xa8) = *Pointer<uint32_t>(0x2a21b8);
        *AddressOf(eastKingTextureEnterFrame, langCellWs[4]).as<uint16_t>() = n;
        eastKingTextureEnterFrame->langCellWs[6] = langCellWs;
        int menuLangFlag = GetMenuLangFlag();
        eastKingMsgCls().cellW = Pointer<EastKingTextureEnterFrame>(menuLangFlag + bytes.address)->langCellWs[0];
        eastKingMsgCls().cellH = 22;
        eastKingMsgCls().maxCols = 30;
        eastKingMsgCls().textSpeed = 0.0f;
        eastKingMsgCls().textSpeedNormal = 0.0f;
        eastKingMsgCls().centerText = 1;
        eastKingMsgCls().fontTexture = 26;
        eastKingMsgCls().glyphBuf = Pointer<char>(glyphBuf);
        ClsMes_SetBuff(EastKingMsgCls, packFile);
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
        Pointer<FVector> out(frame + 0x20);
        if (int(self->foodKind) < 0)
            return 0;
        CFish_GetPosition(self, out);
        if (self->foodRange <= 0.0f)
            return 0;
        Float distVector = DistVector2(AddressOf(self, foodPosX), out);
        if (distVector > self->foodRange)
            return 0;
        int rand_check2 = rand_check(0.3f * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int flag = 1;
        if (!rand_check2)
            flag = 0;
        return flag;
    }

    // CFish::EatFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240250, "EatFood__5CFishFv", int, CFish_EatFood, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> out(frame + 0x20);
        CFish_GetPosition(self, out);
        if (self->foodRange <= 0.0f)
            return 0;
        if (DistVector2(AddressOf(self, foodPosX), out) > 1.0f)
            return 0;
        int rand_check2 = rand_check(0.5f * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int flag = 1;
        if (!rand_check2)
            flag = 0;
        return flag;
    }

    // CFish::BiteHook(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240310, "BiteHook__5CFishFv", int, CFish_BiteHook, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> out(frame + 0x20);
        CFish_GetPosition(self, out);
        if (self->foodRange <= 0.0f)
            return 0;
        if (DistVector2(AddressOf(self, foodPosX), out) > 1.0f)
            return 0;
        int rand_check2 = rand_check(0.5f * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int flag = 1;
        if (!rand_check2)
            flag = 0;
        return flag;
    }

    // CFish::LeaveFood(): it calls rand_check.
    DC_FUNCTION(0x2403d0, "LeaveFood__5CFishFv", int, CFish_LeaveFood, (Pointer<CFish> self))
    {
        if (int(self->foodKind) < 0)
            return 1;
        int rand_check2 = rand_check.from(0x2403fc)(0.1f);
        int flag = 1;
        if (!rand_check2)
            flag = 0;
        return flag;
    }

    // CFish::LeaveHook(): it calls rand_check.
    DC_FUNCTION(0x240420, "LeaveHook__5CFishFv", int, CFish_LeaveHook, (Pointer<CFish> self))
    {
        if (int(self->foodKind) < 0)
            return 1;
        int rand_check2 = rand_check.from(0x24044c)(0.1f);
        int flag = 1;
        if (!rand_check2)
            flag = 0;
        return flag;
    }

    // CFish::SetCPoly(CCPoly *, int): a leaf (no calls).
    DC_FUNCTION(0x240470, "SetCPoly__5CFishFP6CCPolyi", void, CFish_SetCPoly, (Pointer<CFish> self, int cpoly2, int cpolyCount))
    {
        self->cpoly = cpoly2;
        self->cpolyCount = cpolyCount;
    }

    // rand_check(float): it calls rand, fptosi.
    DC_FUNCTION(0x240050, "rand_check__Ff", int, rand_check, (Float a0))
    {
        int n = rand();
        Float f = 1000.0f * a0;
        fptosi(f);
        if (n % 1000 >= fptosi(f))
            return 0;
        return 1;
    }

    // CFish::Step(): it calls CFish::GetPosition, GetActCnt2, CFish::FindFood, CFish::EatFood, CFish::LeaveFood,
    // CFish::BiteHook, CFish::LeaveHook, rand and others.
    DC_FUNCTION(0x240480, "Step__5CFishFv", void, CFish_Step, (Pointer<CFish> self))
    {
        Frame<0x50c0> frame;
        Pointer<FVector> out(frame + 0x40);
        Pointer<FVector> rotation(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> position(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<uint8_t> collisionPoly(frame + 0x90);
        Pointer<BoxCorners> boxCorners(frame + 0x5090);
        Pointer<FVector> position2(frame + 0x50b0);
        if (self->kind >= 0)
        {
            Float f = 0.05f;
            Float f2 = 0.01f;
            CFish_GetPosition(self, out);
            if (self->stateTimer < 0 || self->state == -1)
            {
                self->stateTimer = GetActCnt2();
                int state = self->state;
                switch (state)
                {
                case 6:
                    if (CFish_EatFood(self))
                        self->state = 7;
                    if (CFish_LeaveFood(self))
                    {
                        self->state = 9;
                        self->stateTimer = self->stateTimer >> 1;
                    }
                    break;
                case 7:
                    if (CFish_BiteHook(self))
                        self->state = 8;
                    if (CFish_LeaveHook(self))
                        self->state = 9;
                    break;
                case 8:
                    self->state = 9;
                    self->stateTimer = self->stateTimer << 1;
                    break;
                case 9:
                    self->state = -1;
                    break;
                default:
                    if (state == -1 && CFish_FindFood(self))
                        self->state = 6;
                    break;
                }
            }
            if (self->moveTimer <= 0)
            {
                if (self->moveMode == -1)
                    self->moveMode = 1;
                else
                {
                    int n = rand();
                    int moveMode = n & 1;
                    if (n < 0 && moveMode)
                        moveMode -= 2;
                    self->moveMode = moveMode;
                }
                self->moveTimer = GetActCnt();
                self->targetSpeed = 0.0f;
                if (self->moveMode)
                {
                    Float targetRotY = 6.2831855f * (Float(rand()) / 2.1474836e+09f);
                    self->targetRotY = targetRotY;
                    self->targetRotY = AngleLimit(targetRotY);
                    self->moveTimer += 30;
                    self->targetSpeed = 0.2f + 0.5f * Float(rand()) / 2.1474836e+09f;
                }
            }
            if (self->state == 6)
            {
                self->targetRotY = atan2f(self->foodPosX - out->x, self->foodPosZ - out->z);
                self->targetSpeed = 0.1f;
                if (DistVector2(AddressOf(self, foodPosX), out) < 1.0f)
                    self->targetSpeed = 0.0f;
            }
            if (self->state == 7)
            {
                self->targetRotY = atan2f(self->foodPosX - out->x, self->foodPosZ - out->z);
                self->targetSpeed = 0.0f;
            }
            if (self->state == 8)
            {
                Float atan2f2 = atan2f(self->foodPosX - out->x, self->foodPosZ - out->z);
                Float targetRotY = atan2f2 + 0.2f * (Float(rand()) / 2.1474836e+09f);
                self->targetRotY = targetRotY;
                self->targetRotY = AngleLimit(targetRotY);
                self->targetSpeed = 0.0f;
            }
            if (self->state == 11)
            {
                Float targetRotY = 6.2831855f * (Float(rand()) / 2.1474836e+09f);
                self->targetRotY = targetRotY;
                self->targetRotY = AngleLimit(targetRotY);
                self->targetSpeed = 0.5f;
                f *= 2.0f;
                f2 *= 2.0f;
            }
            if (self->state == 9)
            {
                Float atan2f2 = atan2f(self->foodPosX - out->x, self->foodPosZ - out->z);
                self->targetRotY = atan2f2;
                self->targetRotY = AngleLimit(atan2f2 - 3.1415927f);
                self->targetSpeed = 0.5f;
            }
            self->moveTimer--;
            self->stateTimer--;
            CFish_GetRotation(self, rotation);
            rotation->z = 0.0f;
            rotation->x = 0.0f;
            rotation->y = AngleInterpolate(rotation->y, self->targetRotY, f, 0);
            CFish_SetRotation(self, rotation);
            Float speed2 = self->speed;
            if (speed2 < self->targetSpeed)
            {
                Float speed3 = speed2 + f2;
                self->speed = speed3;
                Float targetSpeed = self->targetSpeed;
                if (speed3 > targetSpeed)
                    self->speed = targetSpeed;
            }
            Float speed3 = self->speed;
            if (speed3 > self->targetSpeed)
            {
                Float speed4 = speed3 - f2;
                self->speed = speed4;
                Float targetSpeed = self->targetSpeed;
                if (speed4 < targetSpeed)
                    self->speed = targetSpeed;
            }
            Float sinf2 = sinf(rotation->y);
            vector->x = self->speed * sinf2;
            vector->y = 0.0f;
            Float cosf2 = cosf(rotation->y);
            vector->z = self->speed * cosf2;
            vector->w = 0.0f;
            switch (self->moveMode)
            {
            case 0:
                CFish_SetMotion(self, 6, 0);
                break;
            case 1:
                CFish_SetMotion(self, 0, 0);
                break;
            case 2:
                CFish_SetMotion(self, 1, 0);
                break;
            }
            int state = self->state;
            if (state == 8 || state == 11)
                CFish_SetMotion(self, 1, 0);
            Float secondModelScale = self->secondModelScale;
            self->secondModelVtable->setScaleXyz(AddressOf(self, gapD0C[1348]), secondModelScale, secondModelScale, secondModelScale);
            Float firstModelScale = self->firstModelScale;
            self->firstModelVtable->setScaleXyz(AddressOf(self, gap09C[4]), firstModelScale, firstModelScale, firstModelScale);
            if (self->useSecondModel)
                self->secondModelVtable->step(AddressOf(self, gapD0C[1348]));
            else
                self->firstModelVtable->step(AddressOf(self, gap09C[4]));
            CFish_GetPosition(self, out);
            sceVu0AddVector(position, out, vector);
            if (self->cpoly)
            {
                Float x = out->x;
                boxCorners->maxX = 10.0f + x;
                Float y = out->y;
                boxCorners->maxY = 10.0f + y;
                Float z = out->z;
                boxCorners->maxZ = z;
                boxCorners->minX = x - 10.0f;
                boxCorners->minY = y;
                boxCorners->minZ = z - 10.0f;
                int pickUpNearPoly = PickUpNearPoly(collisionPoly, boxCorners, self->cpoly, self->cpolyCount);
                if (CheckHit(collisionPoly, pickUpNearPoly, out, position, vector2, 0, 0) < 0)
                    CFish_SetPosition(self, position);
                CFish_GetPosition(self, out);
                CheckWidth(collisionPoly, pickUpNearPoly, out, 2.0f * self->secondModelScale, position, 0);
                CFish_SetPosition(self, position);
            }
            if (self->moveMode == 10)
            {
                copyBytes(position2, 0x296560, 16);
                CFish_SetPosition(self, position2);
                CFish_SetRotation(self, position2);
            }
        }
    }
}
