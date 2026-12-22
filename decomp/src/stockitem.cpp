// CStockItem, the save data's stock (save_data + 0x7FF8): items, weapons and attachments kept in town.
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CStockItem::Initialize(): the stock cleared.
    DC_FUNCTION(0x23f590, "Initialize__10CStockItemFv", void, CStockItem_Initialize, (int self))
    {
        at_103568(self, 0, 120);
        at_103568(self + 120, 0, 120);
        at_103568(self + 240, 0, 7440);
        at_103568(self + 7680, 0, 960);
    }

    // int CStockItem::SearchSpace(int, int): a free place of a kind.
    DC_FUNCTION(0x23f600, "SearchSpace__10CStockItemFii", int, CStockItem_SearchSpace, (Pointer<CStockItem> self, int a1, int a2))
    {
        if (a2 == 2)
        {
            int itemId = int16_t(Pointer<AttachList>((a1 << 5) + self.address + 7680)->itemId);
            if (itemId < 81)
                return 0;
            return itemId;
        }
        if (a2 == 1)
        {
            int weaponId = int16_t(Pointer<WeaponHave>((((a1 << 5) - a1) << 3) + self.address + 240)->weaponId);
            if (weaponId >= 257)
                return weaponId;
            return 0;
        }
        if (a2)
            return 0;
        int items = int16_t(self->items[a1]);
        if (items >= 132 && items < 256)
            return items;
        return 0;
    }

    // int CStockItem::GetNowModeSpace(int): the free places of a kind (SearchSpace).
    DC_FUNCTION(0x23ff90, "GetNowModeSpace__10CStockItemFi", int, CStockItem_GetNowModeSpace, (int self, int a1))
    {
        Frame<0x60> frame;
        int n = frame + 0x50;
        Float mode2Places = asFloat(stockModeSpaces().mode2Places);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x296038);
        Member(GetNowModeSpaceFrame, spaces[2], uint32_t(n + 8)) = mode2Places.bits;
        int i = 0;
        for (;;)
        {
            if (i >= int(Pointer<GetNowModeSpaceFrame>(frame + 0)->spaces[a1]))
                return -1;
            loopTurned();
            if (!CStockItem_SearchSpace(self, i, a1))
                return i;
            i++;
        }
    }

    // void CStockItem::SetItemToPos(int, short *, short *): an item put at a place.
    DC_FUNCTION(0x23f6c0, "SetItemToPos__10CStockItemFiPsPs", void, CStockItem_SetItemToPos, (int self, int a1, int a2, int a3))
    {
        Pointer<CStockItem> stockItem(self + (a1 << 1));
        int items = int16_t(stockItem->items[0]);
        stockItem->items[0] = *Pointer<uint16_t>(a2);
        *Pointer<uint16_t>(a2) = items;
        int counts = int16_t(stockItem->counts[0]);
        stockItem->counts[0] = *Pointer<uint16_t>(a3);
        *Pointer<uint16_t>(a3) = counts;
    }

    // void CStockItem::GetItemInfo(int, short *, short *): the item at a place.
    DC_FUNCTION(0x23f6f0, "GetItemInfo__10CStockItemFiPsPs", void, CStockItem_GetItemInfo, (int self, int a1, int a2, int a3))
    {
        Pointer<CStockItem> stockItem(self + (a1 << 1));
        *Pointer<uint16_t>(a2) = stockItem->items[0];
        *Pointer<uint16_t>(a3) = stockItem->counts[0];
    }

    // void CStockItem::SetWepToPos(int, WEAPON_HAVE *): a weapon put at a place.
    DC_FUNCTION(0x23f710, "SetWepToPos__10CStockItemFiP11WEAPON_HAVE", void, CStockItem_SetWepToPos, (int self, int a1, int a2))
    {
        Frame<0x130> frame;
        int n = self + (((a1 << 5) - a1) << 3) + 240;
        at_1033b0(frame + 0x30, n, 248);
        at_1033b0(n, a2, 248);
        at_1033b0(a2, frame + 0x30, 248);
    }

    // WEAPON_HAVE *CStockItem::GetWeaponInfo(int, WEAPON_HAVE *): the weapon at a place, copied.
    DC_FUNCTION(0x23f790, "GetWeaponInfo__10CStockItemFiP11WEAPON_HAVE", int, CStockItem_GetWeaponInfo, (int self, int a1, int a2))
    {
        return at_1033b0(a2, self + (((a1 << 5) - a1) << 3) + 240, 248);
    }

    // void CStockItem::SetAttachToPos(int, ATTACH_LIST *): an attachment put at a place.
    DC_FUNCTION(0x23f7d0, "SetAttachToPos__10CStockItemFiP11ATTACH_LIST", void, CStockItem_SetAttachToPos, (int self, int a1, int a2))
    {
        Frame<0x50> frame;
        int n = self + (a1 << 5) + 7680;
        at_1033b0(frame + 0x30, n, 32);
        at_1033b0(n, a2, 32);
        at_1033b0(a2, frame + 0x30, 32);
    }

    // ATTACH_LIST *CStockItem::GetAttachInfo(int, ATTACH_LIST *): the attachment at a place, copied.
    DC_FUNCTION(0x23f850, "GetAttachInfo__10CStockItemFiP11ATTACH_LIST", int, CStockItem_GetAttachInfo, (int self, int a1, int a2))
    {
        return at_1033b0(a2, self + (a1 << 5) + 7680, 32);
    }

    // int CStockItem::SearchItem(int): an item's place in the stock (printed if none).
    DC_FUNCTION(0x23f890, "SearchItem__10CStockItemFi", int, CStockItem_SearchItem, (Pointer<CStockItem> self, int a1))
    {
        int n, i, i2, i3;
        if (a1 < 81)
            return 0;
        n = 0;
        if ((a1 <= 0 || a1 >= 81) && a1 < 257)
        {
            if (a1 >= 81 && a1 < 132)
            {
                i = 0;
                for (;;)
                {
                    if (i >= 30)
                        goto L1;
                    loopTurned();
                    if (int16_t(Pointer<AttachList>((i << 5) + self.address + 7680)->itemId) == a1)
                        break;
                    i++;
                }
                n = 1;
            }
            else if (a1 >= 132 && a1 < 256)
            {
                i2 = 0;
                for (;;)
                {
                    if (i2 >= 60)
                        goto L1;
                    loopTurned();
                    if (a1 == int16_t(self->items[i2]))
                        break;
                    i2++;
                }
                n = 1;
            }
        }
        else
        {
            i3 = 0;
            for (;;)
            {
                if (i3 >= 30)
                    goto L1;
                loopTurned();
                if (int16_t(Pointer<WeaponHave>((((i3 << 5) - i3) << 3) + self.address + 240)->weaponId) == a1)
                    break;
                i3++;
            }
            n = 1;
        }
    L1:
        if (n)
            at_104698(0x29fc00);
        else
            at_104698(0x29fc20);
        return n;
    }

    // int GetNowItemNum(short, ITEM_PACK *): how many of an item a pack holds.
    DC_FUNCTION(0x232130, "GetNowItemNum__FsP9ITEM_PACK", int, GetNowItemNum, (int a0, Pointer<ItemPack> a1))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < int8_t(a1->size)); i2++)
        {
            if (int16_t(a1->items[i2]) == int16_t(a0))
                i++;
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 3)
                return i;
            loopTurned();
            Pointer<ItemPack> itemPack((i3 << 1) + a1.address);
            if (int16_t(itemPack->slotItems[0]) == int16_t(a0))
                i += int16_t(itemPack->slotCounts[0]);
            i3++;
        }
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
        at_103568(a1.address, 0, 248);
        a1->weaponId = i;
        a1->attack = weaponData->attack;
        a1->endurance = weaponData->endurance;
        a1->speed = weaponData->speed;
        a1->magic = weaponData->magic;
        a1->maxWhp = weaponData->maxWhp;
        a1->whp = Float(int16_t(a1->maxWhp)).bits;
        int n = 5;
        int n2 = 0;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<WeaponHave> weaponHave(i2 + a1.address);
            weaponHave->elementValues[0] = weaponData->elementValues[i2];
            int elementValues = int8_t(weaponHave->elementValues[0]);
            if (n2 < elementValues)
            {
                n2 = elementValues;
                n = i2;
            }
        }
        a1->element = n;
        for (int i3 = 0; turn(i3 < 10); i3++)
            Pointer<WeaponHave>(i3 + a1.address)->vsValues[0] = weaponData->vsValues[i3];
        a1->statusFlags = weaponData->statusFlags;
        if (IsDefaultWeapon(int16_t(a1->weaponId)) >= 0)
            return;
        int n3 = at_1046f8() % 1000;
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
    DC_FUNCTION(0x225810, "PlusAttachmentVolume__FP11ATTACH_LISTP11ATTACH_LISTf", void, PlusAttachmentVolume, (int a0, int a1, Float a2))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            int n = i << 1;
            Pointer<AttachList> attachList(n + a0);
            attachList->values[0] = fptosi(Float(int16_t(attachList->values[0])) + Float(int16_t(Pointer<AttachList>(n + a1)->values[0])) * a2);
        }
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<AttachList> attachList2(i2 + a0);
            attachList2->elements[0] = fptosi(Float(int8_t(attachList2->elements[0])) + Float(int8_t(*Pointer<uint8_t>(i2 + a1 + 16))) * a2);
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return;
            loopTurned();
            Pointer<AttachList> attachList3(i3 + a0);
            attachList3->vsValues[0] = fptosi(Float(int8_t(attachList3->vsValues[0])) + Float(int8_t(*Pointer<uint8_t>(i3 + a1 + 21))) * a2);
            i3++;
        }
    }

    // TransWepNoNewToOld(int): it calls printf.
    DC_FUNCTION(0x2256e0, "TransWepNoNewToOld__Fi", int, TransWepNoNewToOld, (int a0))
    {
        int i = a0;
        at_104698(0x29ee10);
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
        at_104698(0x29ee30);
        return i;
    }

    // DeleteItemAfterUseItem(short, ITEM_PACK *): a leaf (no calls).
    DC_FUNCTION(0x2321c0, "DeleteItemAfterUseItem__FsP9ITEM_PACK", void, DeleteItemAfterUseItem, (int a0, Pointer<ItemPack> a1))
    {
        int n, i, n2, i2, n3;
        Pointer<ItemPack> itemPack, itemPack2;
        n = 0;
        i = 0;
        for (;;)
        {
            if (i >= int8_t(a1->size))
                goto L1;
            loopTurned();
            itemPack = Pointer<ItemPack>((i << 1) + a1.address);
            n2 = itemPack.address + 14;
            if (int16_t(itemPack->items[0]) == int16_t(a0))
                break;
            i++;
        }
        Element(ItemPack, items, uint32_t(n2)) = 65535;
        n = 1;
    L1:
        if (n)
            return;
        i2 = 0;
        for (;;)
        {
            if (i2 >= 3)
                return;
            loopTurned();
            itemPack2 = Pointer<ItemPack>((i2 << 1) + a1.address);
            n3 = itemPack2.address + 2;
            if (int16_t(itemPack2->slotItems[0]) == int16_t(a0))
                break;
            i2++;
        }
        itemPack2->slotCounts[0]--;
        if (int16_t(itemPack2->slotCounts[0]) > 0)
            return;
        Element(ItemPack, slotItems, uint32_t(n3)) = 65535;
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
        at_1033b0(a1, GetAttachData(a0), 32);
    }

    // ItemDataToHaveCopy(int): it calls GetItemData, rand, printf.
    DC_FUNCTION(0x2326c0, "ItemDataToHaveCopy__Fi", int, ItemDataToHaveCopy, (int a0))
    {
        if (a0 < 132 || a0 >= 257)
            return 0;
        Pointer<UseItemData> itemData(GetItemData(a0));
        if (!itemData)
            return -1;
        int amounts = int16_t(itemData->amounts[0]);
        if (a0 == 235)
        {
            int i = at_1046f8() % 360;
            if (i < 180)
                i += 180;
            amounts = ((i << 4) - i) << 2;
        }
        if (a0 >= 132 && a0 < 136)
            amounts = at_1046f8() % 5 + 3;
        at_104698(0x29f258);
        return amounts;
    }

    // DrawFullSizePicture(CTexture *, int, int, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x2327d0, "DrawFullSizePicture__FP8CTextureiii", void, DrawFullSizePicture, (int a0, int a1, int a2, int a3))
    {
        Frame<0x20> frame;
        if (!a0)
            return;
        int h = menuDispRc().h;
        int w = menuDispRc().w;
        Pointer<IntRect>(frame + 0x10)->x = a1;
        Member(IntRect, y, frame + 0x14) = a2;
        Member(IntRect, w, frame + 0x18) = w;
        Member(IntRect, h, frame + 0x1c) = h;
        DrawMenu2DSprite(a0, frame + 0x10, 0x1da6a90, a3);
    }

    // EastKingTextureEnter(): it calls ReadBGSync, SndBgmSyncBG, GetReadBGFile, sprintf, GetPackFile,
    // CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpTextureList, CTextureManager::LoadTextureBlockEX and
    // others.
    DC_FUNCTION(0x232830, "EastKingTextureEnter__Fv", void, EastKingTextureEnter, ())
    {
        Frame<0xb0> frame;
        World &w = world();
        if (w.eastKing.ready)
            return;
        if (ReadBGSync())
            return;
        if (SndBgmSyncBG())
            return;
        int i = 0x295660;
        int i2 = frame + 0x30;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int argument = w.eastKing.argument;
        Member(TextureFileEntry, slot, frame + 0x34) = argument;
        Member(TextureFileEntry, slot, frame + 0x40) = argument;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int i4 = 0x295690;
        int i5 = frame + 0x60;
        int i6 = 4;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        int n = frame + 0x60;
        at_105058(n, n);
        Pointer<TextureFileEntry>(frame + 0x3c)->name = GetPackFile2(readBGFile->data, frame + 0x60, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.eastKing.argument);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x30);
        int n2 = w.eastKing.buffer + ((int(readBGFile->size) >> 4) << 4) + 16;
        int packFile2 = GetPackFile2(readBGFile->data, 0x29f288, 0);
        eastKingMsgCls().cols = 70;
        eastKingMsgCls().rows = 10;
        eastKingMsgCls().lineCount = 0;
        eastKingMsgCls().textWidthPx = 0;
        eastKingMsgCls().textHeightPx = 0;
        eastKingMsgCls().fade = 0;
        eastKingMsgCls().fadeIn = 1;
        eastKingMsgCls().textSpeed = eastKingMsgCls().textSpeedNormal;
        eastKingMsgCls().pageEnd = 0;
        eastKingMsgCls().shownChars = 0;
        eastKingMsgCls().entriesDone = 0;
        eastKingMsgCls().pageStart = 0;
        eastKingMsgCls().pageLast = 0;
        ClsMes_InitMesWinTbl(0x1da9080);
        eastKingMsgCls().clutDefault = eastKingMsgCls().clutNow;
        eastKingMsgCls().waitFrames = 0;
        eastKingMsgCls().pageFrames = 0;
        eastKingMsgCls().pageAutoFrames = 0;
        eastKingMsgCls().mesId = -1;
        eastKingMsgCls().alpha = 128;
        for (int i7 = 0; turn(i7 < 10); i7++)
            Element(ClsMes, textVars, uint32_t((i7 << 2) + 0x1daa760)) = -1;
        for (int i8 = 0; turn(i8 < 8); i8++)
            Element(ClsMes, numbers, uint32_t((i8 << 2) + 0x1daa788)) = 0;
        eastKingMsgCls().number = 0;
        eastKingMsgCls().numberSigned = 0;
        eastKingMsgCls().numberZero = 1;
        eastKingMsgCls().numberNarrow = 0;
        eastKingMsgCls().extraW = -1;
        eastKingMsgCls().extraH = -1;
        eastKingMsgCls().cursorLine = -1;
        eastKingMsgCls().cursorY = 0;
        eastKingMsgCls().cursorOnly = 0;
        for (int i9 = 0; turn(i9 < 10); i9++)
        {
            int n3 = i9 << 3;
            Pointer<MesLinePos>(n3 + 0x1daa7d0)->x = -1;
            Member(MesLinePos, y, uint32_t(n3 + 0x1daa7d4)) = -1;
        }
        ClsMes_SetMesFukidashi(0x1da9080, 4);
        int n4 = frame + 0xa8;
        int n5 = int16_t(*Pointer<uint16_t>(0x2a21bc));
        int n6 = *Pointer<uint8_t>(0x2a21be);
        *Pointer<uint32_t>(n4) = *Pointer<uint32_t>(0x2a21b8);
        *Pointer<uint16_t>(n4 + 4) = n5;
        Member(EastKingTextureEnterFrame, langCellWs[6], uint32_t(n4 + 6)) = n6;
        int menuLangFlag = GetMenuLangFlag();
        eastKingMsgCls().cellW = int8_t(Pointer<EastKingTextureEnterFrame>(menuLangFlag + (frame + 0))->langCellWs[0]);
        eastKingMsgCls().cellH = 22;
        eastKingMsgCls().maxCols = 30;
        eastKingMsgCls().textSpeed = 0;
        eastKingMsgCls().textSpeedNormal = 0;
        eastKingMsgCls().centerText = 1;
        eastKingMsgCls().fontTexture = 26;
        eastKingMsgCls().glyphBuf = n2;
        ClsMes_SetBuff(0x1da9080, packFile2);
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
        return at_1046f8() % 100 + 20;
    }

    // GetActCnt2(): it calls rand.
    DC_FUNCTION(0x240130, "GetActCnt2__Fv", int, GetActCnt2, ())
    {
        return at_1046f8() % 30 + 20;
    }

    // CFish::FindFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240180, "FindFood__5CFishFv", int, CFish_FindFood, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        if (int(self->foodKind) < 0)
            return 0;
        CFish_GetPosition(self, frame + 0x20);
        if (asFloat(self->foodRange) <= 0.0f)
            return 0;
        Float distVector2 = DistVector2(self.address + 144, frame + 0x20);
        if (distVector2 > asFloat(self->foodRange))
            return 0;
        int rand_check2 = rand_check(asFloat(*Pointer<uint32_t>(0x2a1a80)) * asFloat(*Pointer<uint32_t>((self->foodKind << 2) + self.address + 24)));
        int n = 1;
        if (!rand_check2)
            n = 0;
        return n;
    }

    // CFish::EatFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_FUNCTION(0x240250, "EatFood__5CFishFv", int, CFish_EatFood, (Pointer<CFish> self))
    {
        Frame<0x30> frame;
        CFish_GetPosition(self, frame + 0x20);
        if (asFloat(self->foodRange) <= 0.0f)
            return 0;
        if (DistVector2(self.address + 144, frame + 0x20) > 1.0f)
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
        CFish_GetPosition(self, frame + 0x20);
        if (asFloat(self->foodRange) <= 0.0f)
            return 0;
        if (DistVector2(self.address + 144, frame + 0x20) > 1.0f)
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
        int rand_check2 = rand_check(asFloat(*Pointer<uint32_t>(0x2a1870)));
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
        int rand_check2 = rand_check(asFloat(*Pointer<uint32_t>(0x2a1870)));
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
        int at_1046f82 = at_1046f8();
        Float f = 1000.0f * a0;
        fptosi(f);
        if (at_1046f82 % 1000 >= fptosi(f))
            return 0;
        return 1;
    }

    // CFish::Step(): it calls CFish::GetPosition, GetActCnt2, CFish::FindFood, CFish::EatFood, CFish::LeaveFood,
    // CFish::BiteHook, CFish::LeaveHook, rand and others.
    DC_FUNCTION(0x240480, "Step__5CFishFv", void, CFish_Step, (Pointer<CFish> self))
    {
        Frame<0x50c0> frame;
        if (int(self->kind) >= 0)
        {
            Float f = asFloat(*Pointer<uint32_t>(0x2a1a84));
            Float f2 = asFloat(*Pointer<uint32_t>(0x2a1a50));
            CFish_GetPosition(self, frame + 0x40);
            if (int(self->stateTimer) < 0 || self->state == 0xffffffff)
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
                        self->stateTimer = int(self->stateTimer) >> 1;
                    }
                }
            }
            if (int(self->moveTimer) <= 0)
            {
                if (self->moveMode == 0xffffffff)
                    self->moveMode = 1;
                else
                {
                    int at_1046f82 = at_1046f8();
                    int i = at_1046f82 & 1;
                    if (at_1046f82 < 0 && i)
                        i -= 2;
                    self->moveMode = i;
                }
                self->moveTimer = GetActCnt();
                self->targetSpeed = 0;
                if (self->moveMode)
                {
                    Float f3 = Float(at_1046f8()) / 2.1474836e+09f;
                    Float f4 = asFloat(*Pointer<uint32_t>(0x2a1a88)) * f3;
                    self->targetRotY = f4.bits;
                    self->targetRotY = AngleLimit(f4).bits;
                    self->moveTimer += 30;
                    Float f5 = 0.5f * Float(at_1046f8()) / 2.1474836e+09f;
                    self->targetSpeed = (asFloat(*Pointer<uint32_t>(0x2a1a8c)) + f5).bits;
                }
            }
            if (self->state == 6)
            {
                self->targetRotY = atan2f(asFloat(self->foodPosX) - asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(self->foodPosZ) - asFloat(Member(FVector, z, frame + 0x48))).bits;
                self->targetSpeed = *Pointer<uint32_t>(0x2a1870);
                if (DistVector2(self.address + 144, frame + 0x40) < 1.0f)
                    self->targetSpeed = 0;
            }
            if (self->state == 7)
            {
                self->targetRotY = atan2f(asFloat(self->foodPosX) - asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(self->foodPosZ) - asFloat(Member(FVector, z, frame + 0x48))).bits;
                self->targetSpeed = 0;
            }
            if (self->state == 8)
            {
                Float atan2f2 = atan2f(asFloat(self->foodPosX) - asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(self->foodPosZ) - asFloat(Member(FVector, z, frame + 0x48)));
                Float f6 = Float(at_1046f8()) / 2.1474836e+09f;
                Float f7 = atan2f2 + asFloat(*Pointer<uint32_t>(0x2a1a8c)) * f6;
                self->targetRotY = f7.bits;
                self->targetRotY = AngleLimit(f7).bits;
                self->targetSpeed = 0;
            }
            if (self->state == 11)
            {
                Float f8 = Float(at_1046f8()) / 2.1474836e+09f;
                Float f9 = asFloat(*Pointer<uint32_t>(0x2a1a88)) * f8;
                self->targetRotY = f9.bits;
                self->targetRotY = AngleLimit(f9).bits;
                self->targetSpeed = Float(0.5f).bits;
                f *= 2.0f;
                f2 *= 2.0f;
            }
            if (self->state == 9)
            {
                Float atan2f3 = atan2f(asFloat(self->foodPosX) - asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(self->foodPosZ) - asFloat(Member(FVector, z, frame + 0x48)));
                self->targetRotY = atan2f3.bits;
                self->targetRotY = AngleLimit(atan2f3 - asFloat(*Pointer<uint32_t>(0x2a18a0))).bits;
                self->targetSpeed = Float(0.5f).bits;
            }
            self->moveTimer--;
            self->stateTimer--;
            CFish_GetRotation(self, frame + 0x50);
            Member(FVector, z, frame + 0x58) = 0;
            Pointer<FVector>(frame + 0x50)->x = 0;
            int n = frame + 0x54;
            Member(FVector, y, uint32_t(n)) = AngleInterpolate(asFloat(Member(FVector, y, uint32_t(n))), asFloat(self->targetRotY), f, 0).bits;
            CFish_SetRotation(self, frame + 0x50);
            Float speed = asFloat(self->speed);
            if (speed < asFloat(self->targetSpeed))
            {
                Float f10 = speed + f2;
                self->speed = f10.bits;
                Float targetSpeed = asFloat(self->targetSpeed);
                if (f10 > targetSpeed)
                    self->speed = targetSpeed.bits;
            }
            Float speed2 = asFloat(self->speed);
            if (speed2 > asFloat(self->targetSpeed))
            {
                Float f11 = speed2 - f2;
                self->speed = f11.bits;
                Float targetSpeed2 = asFloat(self->targetSpeed);
                if (f11 < targetSpeed2)
                    self->speed = targetSpeed2.bits;
            }
            Float sinf2 = sinf(asFloat(Member(FVector, y, uint32_t(n))));
            Pointer<FVector>(frame + 0x60)->x = (asFloat(self->speed) * sinf2).bits;
            Member(FVector, y, frame + 0x64) = 0;
            Float cosf2 = cosf(asFloat(Member(FVector, y, uint32_t(n))));
            Member(FVector, z, frame + 0x68) = (asFloat(self->speed) * cosf2).bits;
            Member(FVector, w, frame + 0x6c) = 0;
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
            int state2 = self->state;
            if (state2 == 8 || state2 == 11)
                CFish_SetMotion(self, 1, 0);
            Float secondModelScale = asFloat(self->secondModelScale);
            callAt<void>(Pointer<CCharacterVtbl>(self->secondModelVtable)->setScaleXyz, int(self.address + 4688), Float(secondModelScale), Float(secondModelScale), Float(secondModelScale));
            Float firstModelScale = asFloat(self->firstModelScale);
            callAt<void>(Pointer<CCharacterVtbl>(self->firstModelVtable)->setScaleXyz, int(self.address + 160), Float(firstModelScale), Float(firstModelScale), Float(firstModelScale));
            if (self->useSecondModel)
                callAt<void>(Pointer<CCharacterVtbl>(self->secondModelVtable)->step, int(self.address + 4688));
            else
                callAt<void>(Pointer<CCharacterVtbl>(self->firstModelVtable)->step, int(self.address + 160));
            CFish_GetPosition(self, frame + 0x40);
            sceVu0AddVector(frame + 0x70, frame + 0x40, frame + 0x60);
            if (self->cpoly)
            {
                Float x = asFloat(Pointer<FVector>(frame + 0x40)->x);
                Pointer<BoxCorners>(frame + 0x5090)->maxX = (10.0f + x).bits;
                Float y = asFloat(Member(FVector, y, frame + 0x44));
                Member(BoxCorners, maxY, frame + 0x5094) = (10.0f + y).bits;
                Float z = asFloat(Member(FVector, z, frame + 0x48));
                Member(BoxCorners, maxZ, frame + 0x5098) = z.bits;
                Member(BoxCorners, minX, frame + 0x50a0) = (x - 10.0f).bits;
                Member(BoxCorners, minY, frame + 0x50a4) = y.bits;
                Member(BoxCorners, minZ, frame + 0x50a8) = (z - 10.0f).bits;
                int pickUpNearPoly = PickUpNearPoly(frame + 0x90, frame + 0x5090, self->cpoly, self->cpolyCount);
                if (CheckHit(frame + 0x90, pickUpNearPoly, frame + 0x40, frame + 0x70, frame + 0x80, 0, 0) < 0)
                    CFish_SetPosition(self, frame + 0x70);
                CFish_GetPosition(self, frame + 0x40);
                CheckWidth(frame + 0x90, pickUpNearPoly, frame + 0x40, 2.0f * asFloat(self->secondModelScale), frame + 0x70, 0);
                CFish_SetPosition(self, frame + 0x70);
            }
            if (self->moveMode == 10)
            {
                int n2 = frame + 0x50b0;
                *Pointer<Quad>(n2) = *Pointer<Quad>(0x296560);
                CFish_SetPosition(self, n2);
                CFish_SetRotation(self, frame + 0x50b0);
            }
        }
    }
}
