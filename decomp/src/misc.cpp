// Small routines of their own: CBound's direction, the editor's key lock check, the
// texture filter switch, CheckChar.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <tuple>

namespace dc::game
{
    using namespace decomp;

    namespace
    {   // gp: 0x2A1EE8, the sprites' texture filter
    }

    // void CBound::SetDir(float *eye, float *at): its view (+ 0x80, sceVu0CameraMatrix with the up vector at
    // 0x251560, copied to the frame) and that view transposed (+ 0x40). s0 this; v1 and a3 copies of the arguments, v0
    // the up vector, as the original leaves them for the camera routine (guest code).
    DC_FUNCTION(0x13d840, "SetDir__6CBoundFPfPf", void, CBound_SetDir2, (Pointer<CBound> self, Pointer<Float> eye, Pointer<Float> at2))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        copyBytes(vector, 0x251560, 16);
        sceVu0CameraMatrix(AddressOf(self, m00), vector, eye, at2);
        sceVu0TransposeMatrix(AddressOf(self, gap034[12]), AddressOf(self, m00));
    }

    // int keylock(): the editor's key lock (world.h: edKeyLock), its low two bits.
    DC_FUNCTION(0x1699e0, "keylock__Fv", int, keylock, ())
    {
        return world().edKeyLock & 3;
    }
    // void setbilinear(int on).
    DC_FUNCTION(0x15bc10, "setbilinear__Fi", void, setbilinear, (int on))
    {
        *linear = on;
    }

    // bool CheckChar(char c): false for a blank (space, tab, line feed, carriage return). a0 the char sign-extended,
    // v1 whether it was one, v0 the last of them compared with, then the answer.
    DC_FUNCTION(0x15fdd0, "CheckChar__Fc", int, CheckChar3, (int c))
    {
        int flag = 0;
        int64_t n = int64_t(int8_t(c));
        if (n == 32)
            flag = 1;
        if (n == 9)
            flag = 1;
        if (n == 10)
            flag = 1;
        if (n == 13)
            return 0;
        return !flag;
    }

    // void CWind::GetWindNoise(float *out): the wind's direction (+ 0x10) scaled by its strength (+ 0x00) times its
    // noise (+ 0x20) (sceVu0ScaleVector, guest code). v0 this, f0/f1 the factors.
    DC_FUNCTION(0x13b4f0, "GetWindNoise__5CWindFPf", void, CWind_GetWindNoise, (Pointer<CWind> self, Pointer<Float> out))
    {
        sceVu0ScaleVector(out, AddressOf(self, gap004[12]), self->velocity * self->gust);
    }

    // void CMapParts::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_FUNCTION(0x19a7b0, "GetPosition__9CMapPartsFPf", void, CMapParts_GetPosition, (Pointer<CMapParts> self, Pointer<Float> out))
    {
        sceVu0CopyVector(out, AddressOf(self, positionX));
    }

    // void *CDataAlloc2<1>::Alloc(int n): n 16-byte units from the pool (+ 0x00 its base, + 0x08 used, + 0x0C its
    // size). Past its size the game prints the overflow (guest code) and hangs there, a loop with a checkpoint.
    DC_FUNCTION(0x1278a0, "Alloc__14CDataAlloc2<1>Fi", int, CDataAlloc2_1_Alloc, (Pointer<CDataAlloc2> self, int a1))
    {
        int used = self->used;
        int used2 = used + a1;
        int size = self->size;
        if (size >= used2)
        {
            int base = self->base + (used << 4);
            self->used = used2;
            return base;
        }
        printf(0x298dd0 /* "Alocation Error! %d/%d\n" */, used, size);
        do
        {
        } while (turn(true));
    }

    // ITEM_INFO *GetCommonItemInfo(int item): the common items' table (0x27DE50, 8 bytes each); items 1-80 at
    // 175 on, the others 81 back. 0 (v0 cleared whole) for item <= 0. at and a0 as the original leaves them.
    DC_FUNCTION(0x1d0dd0, "GetCommonItemInfo__Fi", Pointer<ItemInfo>, GetCommonItemInfo, (int item))
    {
        if (item <= 0)
            return nullptr;
        return (ComItemInfo + (item < 81 ? item + 175 : item - 81) * 8).as<ItemInfo>();
    }

    DC_FUNCTION(0x13dc70, "UpDate__6CBoundFv", void, CBound_UpDate, (Pointer<CBound> self))
    {
        uint32_t attached = self->attached.address;
        if (attached == 2)
            CBound_UpDateDirPos(self);
        else if (attached == 1)
            CBound_UpDateDir(self);
        Pointer<CBound> word00 = self->word00;
        if (!word00)
            return;
        CBound_UpDate(word00);
    }

    // int CNPCharacter::CheckSeq(): whether its sequence changed (+ 0x11B4 against + 0x11B8). v1 the first.
    DC_FUNCTION(0x156450, "CheckSeq__12CNPCharacterFv", int, CNPCharacter_CheckSeq, (Pointer<CNPCharacter> self))
    {
        return (self->seqNow ^ self->seqNext) != 0;
    }

    // int StatusErrCheck(int mask): the current character's (byte + 4 of the user status) status bits (+ 0x42C8 + 4
    // per character) against the mask: 1, or 0 (the low doubleword only, as MOVZ leaves it). v1 the bits & mask.
    DC_FUNCTION(0x1b1930, "StatusErrCheck__Fi", int, StatusErrCheck, (int mask))
    {
        uint32_t dunStatus = world().dunStatus.address;
        return (*Pointer<uint32_t>(dunStatus + (*Pointer<int8_t>(dunStatus + 4) << 2) + 17096) & mask) != 0;
    }

    // int GetMenuLangFlag(): the menu's language (a gp word).
    DC_FUNCTION(0x22ba00, "GetMenuLangFlag__Fv", int, GetMenuLangFlag, ())
    {
        return world().languageCode;
    }

    // int EdCheckItemOver(): the save data's "items over" word (GetDngStatus + 0x431C).
    DC_FUNCTION(0x173210, "EdCheckItemOver__Fv", int, EdCheckItemOver, ())
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        return dngStatus->stockFull;
    }

    // int EdSystemMesCheck(): SystemMesCheck's answer.
    DC_FUNCTION(0x173640, "EdSystemMesCheck__Fv", int, EdSystemMesCheck, ())
    {
        return SystemMesCheck();
    }

    // int EdPadDown(int pad, int button): the button's press (the pad's, at 0x1CBC540) unless the editor locks it
    // (0x1697C0 with the button: 0, v0 cleared whole). v1 keeps the pad across the first call, as the original.
    DC_FUNCTION(0x169990, "EdPadDown__Fii", int, EdPadDown, (int pad, int button))
    {
        if (!check_key_mode(button))
            return 0;
        return CGamePad_Down(GamePad, pad);
    }

    // void MenuTextureReload(int i): the menu texture's file reloaded (0x12E280, then 0x133070 with the menu's texture
    // list at 0x1C75870, the file and i). s0 i.
    DC_FUNCTION(0x22d0e0, "MenuTextureReload__Fi", void, MenuTextureReload, (int i))
    {
        CTextureManager_ReloadTexture(TexManager, GetVif1Packet(), i);
    }

    // int CUserStatus::CheckLife(): the current character's (byte + 4) life: alive when its HP (+ 0x12 + 2 per
    // character) is above 0, unless its half-word at + 0x8A68 is set and + 0x8A5C is not above 0. 1, or v0 cleared
    // whole. a1 the
    // character times 2, v1 this plus it, at v1 + 0x10000 (the original's lui).
    DC_FUNCTION(0x1be890, "CheckLife__11CUserStatusFv", int, CUserStatus_CheckLife, (Pointer<CDngStatusData> self))
    {
        int chara2 = self->chara;
        if (self->lifeSteps[chara2] && self->nextLife[chara2] <= 0)
            return 0;
        if (self->hp[chara2] > 0)
            return 1;
        return 0;
    }

    // CSound::GetMidiState(): its MIDI state's address (0x1CE8240).
    DC_FUNCTION(0x143b50, "GetMidiState__6CSoundFv", int, CSound_GetMidiState, (int self))
    {
        return midi_state.address;
    }

    // int GetNumberKeta(int n): n's decimal digits (n / 10 until below 10, HI/LO as the last DIV leaves them).
    DC_FUNCTION(0x22df00, "GetNumberKeta__Fi", int, GetNumberKeta, (int n))
    {
        int i = 1;
        while (turn(n >= 10))
        {
            n = n / 10;
            i++;
        }
        return i;
    }

    // bool CheckChar(char c) (0x13B210): not a blank (space, tab, line feed, carriage return). v1 1 when blank, a0 c
    // sign-extended, v0 0xD as the last compare leaves it before the answer.
    DC_FUNCTION(0x13b210, "CheckChar__Fc", int, CheckChar, (int c))
    {
        int flag = 0;
        int n = int8_t(c & 255);
        if (n == 32)
            flag = 1;
        if (n == 9)
            flag = 1;
        if (n == 10)
            flag = 1;
        if (n == 13)
            return 0;
        return !flag;
    }

    // MENU_ICON_INFO *GetMenuIconInfo(int i): the icon's entry (0x28 bytes) in its language's table (0x2945A0, 0x230
    // per language). s0 i; v1 the language's table.
    DC_FUNCTION(0x22df40, "GetMenuIconInfo__Fi", Pointer<MenuIconInfo>, GetMenuIconInfo, (int i))
    {
        return (MenuIcon + (i * 40 + GetMenuLangFlag() * 560)).as<MenuIconInfo>();
    }

    // CFrame *CMapObject::GetCollisionFrame(): its collision frame (+ 0xD0), when it has collision (+ 0xC4), placed
    // as the object: its matrix (+ 0x10, 0x127EE0), position (+ 0x60, CFrame::SetPosition 0x128DC0... as called),
    // rotation (+ 0x90, 0x127F50). nullptr: v0 cleared whole. s0 this.
    DC_FUNCTION(0x1574f0, "GetCollisionFrame__10CMapObjectFv", Pointer<CFrame>, CMapObject_GetCollisionFrame, (Pointer<CMapObject> self))
    {
        if (!self->shown)
            return nullptr;
        Pointer<CFrame> collisionFrame = self->collisionFrame;
        if (!collisionFrame)
            return nullptr;
        CFrame_SetPosition(collisionFrame, AddressOf(self, position));
        CFrame_SetRotation(self->collisionFrame, self->rotation.x, self->rotation.y, self->rotation.z);
        CFrame_SetScale2(self->collisionFrame, self->scale.x, self->scale.y, self->scale.z);
        return self->collisionFrame;
    }

    // int FrameOnOff(CFrame *root, char *name, int on): the named frame's (SearchFrame) on/off half-word (+ 0xB0).
    // v0 cleared whole either way. s0 on.
    DC_FUNCTION(0x17dd40, "FrameOnOff__FP6CFramePci", int, FrameOnOff, (Pointer<CFrame> root, Pointer<char> name, int on))
    {
        if (!root)
            return 0;
        if (!name)
            return 0;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(root, name);
        if (!frame2)
            return 0;
        frame2->attr.drawFlags = on;
        return 0;
    }

    // SE_INFO *GetSeInfo(int se): a sound effect's entry (6 bytes each). 0-99 and 500-2799 from the common table
    // (0x25DFB0); 100-299 from the loaded bank's (sndSeBankTable indexes the bank list at gp - 0x7918, 100 the
    // first); 300-399 and 400-499 from the map's and the voice set's tables (sndSeMapTable into 0x265BA0, sndVoiceNo
    // into 0x266580),
    // when one is loaded; else from the common table. Out of range: v0 cleared whole. Registers as the original's.
    DC_FUNCTION(0x15a0b0, "GetSeInfo__Fi", int, GetSeInfo, (int se))
    {
        World &w = world();
        uint32_t n = se;
        if (se < 0)
            return 0;
        if (se >= 2800)
            return 0;
        int sndSeBankTable = w.sndSeBankTable;
        if (sndSeBankTable >= 0 && se >= 100 && se < 300)
            return basic_se_info[sndSeBankTable] + (n - 100) * 6;
        if (se >= 300 && se < 400)
        {
            int sndSeMapTable = w.sndSeMapTable;
            if (sndSeMapTable >= 0)
            {
                int n2 = cap_se_info[sndSeMapTable];
                if (n2)
                    return n2 + (n - 300) * 3 * 2;
            }
        }
        if (se >= 400 && se < 500)
        {
            int sndVoiceNo = w.sndVoiceNo;
            if (sndVoiceNo >= 0)
            {
                int n2 = voice_info[sndVoiceNo];
                if (n2)
                    return n2 + (n - 400) * 3 * 2;
            }
        }
        return (se_info + int(n)).address;
    }

    // CTexture *RetCTex(short item, int &u, int &v): an item's icon. 0 without its info or with no icon (+ 4 < 0); else
    // its cell's u ((icon + 8) mod 8 x 32) and v (icon / 8 x 32), and the texture by its kind (+ 0: 0 and 2 the weapon
    // icons' (world.h: weaponIconTexture), 1 the item icons' (itemIconTexture); another kind leaves s0 as it was).
    DC_FUNCTION(0x22dd90, "RetCTex__FsRiRi", Pointer<CTexture>, RetCTex, (int item, Pointer<int> u, Pointer<int> v))
    {
        World &w = world();
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(int16_t(item));
        if (!commonItemInfo)
            return nullptr;
        int icon = commonItemInfo->icon;
        if (icon < 0)
            return nullptr;
        int n = icon + 8;
        int i = n & 7;
        if (n < 0 && i)
            i -= 8;
        *u = i << 5;
        *v = (icon >> 3) << 5;
        int kind = commonItemInfo->kind;
        Pointer<CTexture> itemIconTexture;
        if (kind != 2 && kind)
        {
            if (kind == 1)
                itemIconTexture = w.itemIconTexture;
        }
        else
            itemIconTexture = w.weaponIconTexture;
        return itemIconTexture;
    }

    // GetMenuTextureDir(): a leaf (no calls).
    DC_FUNCTION(0x22b9f0, "GetMenuTextureDir__Fv", int, GetMenuTextureDir, ())
    {
        return AllMenuTextureDir.address;
    }

    // GetNowSelectLanguage(int): a leaf (no calls).
    DC_FUNCTION(0x22ba10, "GetNowSelectLanguage__Fi", int, GetNowSelectLanguage, (int a0))
    {
        if (a0 < 0 || a0 >= 7)
            a0 = 0;
        return ComMenuContryName[a0];
    }

    // GetPathReadDifferntLang(char *): it calls GetMenuTextureDir, strcpy, GetMenuLangFlag, GetNowSelectLanguage,
    // strcat.
    DC_FUNCTION(0x22ba50, "GetPathReadDifferntLang__FPc", void, GetPathReadDifferntLang, (Pointer<char> a0))
    {
        strcpy(a0, GetMenuTextureDir());
        strcat(a0, GetNowSelectLanguage(GetMenuLangFlag()));
    }

    // LoadFileBGMenuData(...): it calls GetPathReadDifferntLang, strcat, LoadFileBG.
    DC_FUNCTION(0x22bab0, "LoadFileBGMenuData__FPcP1", int, LoadFileBGMenuData, (Pointer<char> a0, int dest))
    {
        Frame<0x40> frame;
        Pointer<FileSize> fileSize(frame + 0x3c);
        if (!a0 || !dest)
            return -1;
        GetPathReadDifferntLang(MenuGrobalDir);
        strcat(MenuGrobalDir, a0);
        LoadFileBG(MenuGrobalDir, dest, fileSize);
        return fileSize->size;
    }

    // MenuTextureDelete(int *): it calls CTextureManager::DeleteTextureBlock, printf.
    DC_FUNCTION(0x22d130, "MenuTextureDelete__FPi", void, MenuTextureDelete, (Pointer<int> a0))
    {
        int i = 0;
        for (;;)
        {
            int n = a0[i];
            if (n == -1)
                return;
            loopTurned();
            CTextureManager_DeleteTextureBlock(TexManager, n);
            printf(0x29f180 /* "delete block: %d\n" */, a0[i]);
            i++;
        }
    }

    // AllFillBoxForMenu(unsigned char, unsigned char, unsigned char, unsigned char): it calls MGFillBox.
    DC_FUNCTION(0x22d1b0, "AllFillBoxForMenu__FUcUcUcUc", int, AllFillBoxForMenu, (int a0, int a1, int a2, int a3))
    {
        int x = a0;
        int y = a1;
        int z = a2;
        int n = a3;
        int n2 = a0 & 255;
        if (n2 < 0 || n2 >= 256)
            x = 128;
        int n3 = y & 255;
        if (n3 < 0 || n3 >= 256)
            y = 128;
        int n4 = z & 255;
        if (n4 < 0 || n4 >= 256)
            z = 128;
        int n5 = n & 255;
        if (n5 < 0 || n5 >= 256)
            n = 128;
        return MGFillBox(Rect(0, 0, 10240, 7168), x, y, z, n);
    }

    // AllFadeForMenu(int): it calls AllFillBoxForMenu.
    DC_FUNCTION(0x22d280, "AllFadeForMenu__Fi", int, AllFadeForMenu, (int frames))
    {
        return AllFillBoxForMenu(0, 0, 0, frames & 255);
    }

    // FrameImageDraw(int, int): it calls CTextureManager::GetTexture, GetVif1Packet, CTextureManager::ReloadTexture,
    // MGSetGsTEXA, set2DSprite.
    DC_FUNCTION(0x22d2b0, "FrameImageDraw__Fii", void, FrameImageDraw, (int a0, int stepFrames))
    {
        Frame<0x50> frame;
        Pointer<GsTexaReg> gsTexaReg(frame + 0x48);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29f198 /* "frame_image" */, -1);
        if (!texture)
            return;
        int vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(TexManager, vif1Packet, texture->group);
        *Pointer<uint8_t>(texture.address + 44) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0x49) = (*Pointer<uint8_t>(frame + 0x49) & -129) | 128;
        *gsTexaReg.as<uint8_t>() = 128;
        MGSetGsTEXA(gsTexaReg);
        int vif1Packet2 = GetVif1Packet();
        int cellValue = a0 & 255;
        set2DSprite6(vif1Packet2, texture, g_MenuDispRc, g_MenuDispRc, cellValue, cellValue, cellValue, stepFrames & 255);
        MGSetGsTEXA(0);
    }

    // MenuTextureClip(int &, int &, int &, int, int): a leaf (no calls).
    DC_FUNCTION(0x22de80, "MenuTextureClip__FRiRiRiii", void, MenuTextureClip, (Pointer<int> a0, Pointer<int> a1, Pointer<int> a2, int top, int bottom))
    {
        int n = *a0;
        if (n < top)
        {
            int n2 = n + *a2;
            if (top < n2)
            {
                *a2 = n2 - top;
                *a1 += top - *a0;
                *a0 = top;
            }
        }
        int n2 = *a0;
        if (n2 >= bottom)
            return;
        if (bottom >= n2 + *a2)
            return;
        *a2 = bottom - n2;
    }

    // GetWeaponDataInfo(int): a leaf (no calls).
    DC_FUNCTION(0x1d0d90, "GetWeaponDataInfo__Fi", Pointer<WeaponData>, GetWeaponDataInfo, (int index))
    {
        if (index < 0)
            return nullptr;
        return (WeaponList + index * 76).as<WeaponData>();
    }

    // GetItemTypeInfo(int, char *): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1d0e30, "GetItemTypeInfo__FiPc", int, GetItemTypeInfo, (int item, Pointer<char> out))
    {
        if (item <= 0)
            return -1;
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        *out = uint8_t(commonItemInfo->kind);
        return commonItemInfo->index;
    }

    // GetItemData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0e80, "GetItemData__Fi", Pointer<UseItemData>, GetItemData, (int item))
    {
        Frame<0x20> frame;
        Pointer<char> itemTypeInfo2(frame + 0x1c);
        int itemTypeInfo = GetItemTypeInfo(item, itemTypeInfo2);
        if (itemTypeInfo2[0] == 1 && itemTypeInfo >= 0)
            return ITEM_LIST + itemTypeInfo;
        return nullptr;
    }

    // GetAttachData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0ef0, "GetAttachData__Fi", int, GetAttachData, (int item))
    {
        Frame<0x20> frame;
        Pointer<char> itemTypeInfo2(frame + 0x1c);
        int itemTypeInfo = GetItemTypeInfo(item, itemTypeInfo2);
        if (!itemTypeInfo2[0] && itemTypeInfo >= 0)
            return (g_AttachList + itemTypeInfo * 32).address;
        return 0;
    }

    // CMapParts::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x19a7e0, "SetPosition__9CMapPartsFPf", void, CMapParts_SetPosition, (Pointer<CMapParts> self, Pointer<Float> a1))
    {
        sceVu0CopyVector(AddressOf(self, positionX), a1);
    }

    // CMapParts::SetPosition(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x19a810, "SetPosition__9CMapPartsFfff", void, CMapParts_SetPosition2, (Pointer<CMapParts> self, Float positionX, Float positionY, Float positionZ))
    {
        self->positionX = positionX;
        self->positionY = positionY;
        self->positionZ = positionZ;
    }

    // CMapParts::SetRotation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x19a830, "SetRotation__9CMapPartsFfff", void, CMapParts_SetRotation, (Pointer<CMapParts> self, Float rotationX, Float rotationY, Float rotationZ))
    {
        self->rotationX = rotationX;
        self->rotationY = rotationY;
        self->rotationZ = rotationZ;
    }

    // LoadMDSFile(unsigned int *, int, int): it calls LoadMDSFile.
    DC_FUNCTION(0x1274a0, "LoadMDSFile__FPUiii", Pointer<CFrameVu1>, LoadMDSFile, (Pointer<int> file, int attr, int a2))
    {
        return LoadMDSFile2(file, VisualData, attr, 0, 0);
    }

    // LoadLODData(CFrameVu1 **, char **, unsigned int *, int): a leaf (no calls).
    DC_FUNCTION(0x1277f0, "LoadLODData__FPP9CFrameVu1PPcPUii", void, LoadLODData, (int a0, int a1, Pointer<int> readBuffer, int a3))
    {
    }

    // LoadCollisionFile(unsigned int *): it calls LoadCollisionFile.
    DC_FUNCTION(0x127800, "LoadCollisionFile__FPUi", int, LoadCollisionFile, (Pointer<int> mdsHeader))
    {
        return LoadCollisionFile2(mdsHeader, VisualData);
    }

    // CCollision::GetPolygon(int, float (*)[4], float (*)[4], float (*)[4]): a leaf (no calls).
    DC_FUNCTION(0x127830, "GetPolygon__10CCollisionFiPA4_fPA4_fPA4_f", int, CCollision_GetPolygon, (Pointer<CCollision> self, int a1, Pointer<FMatrix> a2, Pointer<FMatrix> a3, Pointer<FMatrix> a4))
    {
        return 0;
    }

    // CCollision::GetMaxY(float *): a leaf (no calls).
    DC_FUNCTION(0x127840, "GetMaxY__10CCollisionFPf", int, CCollision_GetMaxY, (Pointer<CCollision> self, Pointer<Float> a1))
    {
        return 0;
    }

    // CCollision::Intersection(float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x127850, "Intersection__10CCollisionFPfPfPf", int, CCollision_Intersection, (Pointer<CCollision> self, Pointer<Float> a1, Pointer<Float> a2, Pointer<Float> a3))
    {
        return 0;
    }

    // CCollision::PickUpNearPoly(CCPoly *): a leaf (no calls).
    DC_FUNCTION(0x127860, "PickUpNearPoly__10CCollisionFP6CCPoly", int, CCollision_PickUpNearPoly, (Pointer<CCollision> self, int a1))
    {
        return 0;
    }

    // CCollision::PickUpNearPoly(CCPoly *, const CBoxVu0 &): a leaf (no calls).
    DC_FUNCTION(0x127870, "PickUpNearPoly__10CCollisionFP6CCPolyRC7CBoxVu0", int, CCollision_PickUpNearPoly2, (Pointer<CCollision> self, int a1, int a2))
    {
        return 0;
    }

    // CCollision::PickUpNearPoly(CCPoly *, float *, float): a leaf (no calls).
    DC_FUNCTION(0x127880, "PickUpNearPoly__10CCollisionFP6CCPolyPff", int, CCollision_PickUpNearPoly3, (Pointer<CCollision> self, int a1, Pointer<Float> a2, Float a3))
    {
        return 0;
    }

    // CCollision::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x127890, "Initialize__10CCollisionFv", void, CCollision_Initialize, (Pointer<CCollision> self))
    {
    }

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x13b020, "SearchCommand__FR9input_strPi", int, SearchCommand, (Pointer<InputText> inputText, Pointer<int> out))
    {
        Frame<0x150> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint8_t> bytes2(frame + 0x50);
        if (!SkipSpace(inputText))
            return 0;
        int i = 0;
        do
        {
            int pos = inputText->pos;
            int c = *Pointer<uint8_t>(inputText->text + pos);
            inputText->pos = pos + 1;
            if (inputText->size < inputText->pos && !i)
                return 0;
            if (!CheckChar(int8_t(c)))
                break;
            Pointer<InfoSearchCommandFrame>(i + bytes.address)->word[0] = c;
            i++;
        } while (turn(true));
        Pointer<InfoSearchCommandFrame>(i + bytes.address)->word[0] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 19)
            {
                *out = 20;
                return 1;
            }
            loopTurned();
            if (!strcmp(Command[i2].name, bytes2))
            {
                *out = i2;
                return 1;
            }
            i2++;
        }
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x13b170, "SkipSpace__FR9input_str", int, SkipSpace, (Pointer<InputText> inputText))
    {
        int text = inputText->text;
        int pos;
        for (pos = inputText->pos; turn(pos < inputText->size); pos++)
        {
            if (CheckChar(int8_t(*Pointer<uint8_t>(text + pos))))
                break;
        }
        inputText->pos = pos;
        if (pos >= inputText->size)
            return 0;
        return 1;
    }

    // PreProcess(input_str &): a leaf (no calls).
    DC_FUNCTION(0x13b270, "PreProcess__FR9input_str", void, PreProcess, (Pointer<InputText> inputText))
    {
        int text = inputText->text;
        int size = 0;
        while (turn(size < inputText->size))
        {
            if (*Pointer<uint8_t>(text + size) == 47 && *Pointer<uint8_t>(text + size + 1) == 47)
            {
                while (turn(size < inputText->size))
                {
                    int n = *Pointer<uint8_t>(text + size);
                    if (n == 10 || n == 13)
                        break;
                    *Pointer<uint8_t>(text + size) = 32;
                    size++;
                }
            }
            if (*Pointer<uint8_t>(text + size) == 47 && *Pointer<uint8_t>(text + size + 1) == 42)
            {
                for (;;)
                {
                    if (size >= inputText->size)
                        goto L1;
                    loopTurned();
                    if (*Pointer<uint8_t>(text + size) == 42 && *Pointer<uint8_t>(text + size + 1) == 47)
                        break;
                    *Pointer<uint8_t>(text + size) = 32;
                    size++;
                }
                *Pointer<uint8_t>(text + size) = 32;
                *Pointer<uint8_t>(text + size + 1) = 32;
            }
            else
                size++;
        L1:
            ;
        }
    }

    // CWind::SetVelocity(float): a leaf (no calls).
    DC_FUNCTION(0x13b4b0, "SetVelocity__5CWindFf", void, CWind_SetVelocity, (Pointer<CWind> self, Float velocity))
    {
        self->velocity = velocity;
    }

    // CWind::GetWind(float *): it calls sceVu0ScaleVector.
    DC_FUNCTION(0x13b4c0, "GetWind__5CWindFPf", void, CWind_GetWind, (Pointer<CWind> self, Pointer<Float> a1))
    {
        sceVu0ScaleVector(a1, AddressOf(self, gap004[12]), self->velocity);
    }

    // CWind::Step(): it calls rand.
    DC_FUNCTION(0x13b530, "Step__5CWindFv", void, CWind_Step, (Pointer<CWind> self))
    {
        Float f = Float(rand()) / 2.1474836e+09f - 0.5f;
        Float gust = self->gust + 0.2f * f;
        self->gust = gust;
        if (gust < 0.0f)
            self->gust = 0.0f;
        if (self->gust <= 1.0f)
            return;
        self->gust = 1.0f;
    }

    // CCloth::Draw(): it calls CFrameVu1::CFrameVu1, CFrameVu1::SetVisual, CFrameAttr::CFrameAttr, CFrame::SetAttr,
    // CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x13b640, "Draw__6CClothFv", void, CCloth_Draw, (Pointer<CCloth> self))
    {
        Frame<0x300> frame;
        Pointer<ClothDrawFrame> clothDrawFrame(frame + 0x0);
        Pointer<CFrame> frame2(frame + 0x20);
        Pointer<FrameAttributes> frameAttributes(frame + 0x290);
        CFrameVu1_construct(AddressOf(frame2, collisionFlags));
        CFrameVu1_SetVisual(AddressOf(frame2, collisionFlags), self);
        Float boxAX = Float(10000);
        frame2->boxAX = boxAX;
        frame2->boxAY = boxAX;
        frame2->boxAZ = boxAX;
        Float boxBX = Float(-10000);
        frame2->boxBX = boxBX;
        frame2->boxBY = boxBX;
        frame2->boxBZ = boxBX;
        for (int i = 0; turn(i < 8); i++)
        {
            clothDrawFrame->corners[0] = frame + 0x40;
            clothDrawFrame->corners[1] = frame + 0x30;
            clothDrawFrame.as<CFrame>()->boxCorners[i + 2].w = 1.0f;
            clothDrawFrame.as<CFrame>()->boxCorners[i + 2].x = Pointer<FVector>(clothDrawFrame->corners[i & 1])->x;
            clothDrawFrame.as<CFrame>()->boxCorners[i + 2].y = Pointer<FVector>(clothDrawFrame->corners[(i & 2) != 0])->y;
            clothDrawFrame.as<CFrame>()->boxCorners[i + 2].z = Pointer<FVector>(clothDrawFrame->corners[(i & 4) != 0])->z;
        }
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 0;
        frameAttributes->renderBit = 0;
        frameAttributes->scissor = 0;
        CFrame_SetAttr(AddressOf(frame2, collisionFlags), frameAttributes, 1, 0);
        CFrame_SetPosition2(AddressOf(frame2, collisionFlags), 0.0f, 0.0f, 0.0f);
        MGDraw(AddressOf(frame2, collisionFlags));
    }

    // CCloth::Clear(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x13b7a0, "Clear__6CClothFv", void, CCloth_Clear, (Pointer<CCloth> self))
    {
        Frame<0xa0> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x60);
        Pointer<CFrame> anchorFrame = self->anchorFrame;
        if (anchorFrame)
            CFrame_GetLWMatrix(anchorFrame, lWMatrix);
        sceVu0ApplyMatrix(AddressOf(self, anchorX), lWMatrix, AddressOf(self, anchorLocalX));
        for (int point2 = 0; turn(point2 < self->columns); point2++)
        {
            for (int rows = 0; turn(rows < self->rows); rows++)
            {
                Pointer<FVector> vector = AddressOf(self, pos[rows].points[point2]);
                self->vel[rows].points[point2].x = 0.0f;
                self->vel[rows].points[point2].y = 0.0f;
                self->vel[rows].points[point2].z = 0.0f;
                if (self->anchorFrame)
                {
                    sceVu0ApplyMatrix(vector, lWMatrix, AddressOf(self, rest[rows].points[point2]));
                    sceVu0CopyVector(AddressOf(self, prev[rows].points[point2]), vector);
                }
            }
        }
    }

    // CCloth::Step(int): it calls CCloth::Clear, CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0SubVector, vuabs,
    // StretchBind2, sceVu0CopyVector, CBound::UpDate and others.
    DC_FUNCTION(0x13b8a0, "Step__6CClothFi", void, CCloth_Step, (Pointer<CCloth> self, int a1))
    {
        Frame<0x1d0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> delta(frame + 0xb0);
        Pointer<FMatrix> lWMatrix(frame + 0xc0);
        Pointer<FVector> direction(frame + 0x100);
        Pointer<uint32_t> values(frame + 0x110);
        Pointer<FVector> vector2(frame + 0x120);
        Pointer<FVector> out(frame + 0x130);
        Pointer<FVector> delta2(frame + 0x140);
        Pointer<FVector> delta3(frame + 0x150);
        Pointer<FVector> delta4(frame + 0x160);
        Pointer<FVector> delta5(frame + 0x170);
        Pointer<FVector> vector3(frame + 0x180);
        Pointer<FVector> normal(frame + 0x190);
        Pointer<FVector> normal2(frame + 0x1a0);
        Pointer<FVector> normal3(frame + 0x1b0);
        Pointer<FVector> normal4(frame + 0x1c0);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        if (a1 < 0)
            CCloth_Clear(self);
        else
        {
            int flag = 0;
            Float floorY = self->floorY;
            for (int rows = 0; turn(rows < self->rows); rows++)
            {
                for (int columns = 0; turn(columns < self->columns); columns++)
                    *Pointer<Quad>(rows * 256 + 0x70000000 + columns * 16) = *AddressOf(self, pos[rows].points[columns]).as<Quad>();
            }
            Pointer<CFrame> anchorFrame = self->anchorFrame;
            if (anchorFrame)
            {
                CFrame_GetLWMatrix(anchorFrame, lWMatrix);
                sceVu0ApplyMatrix(vector, lWMatrix, AddressOf(self, anchorLocalX));
                sceVu0SubVector(delta, vector, AddressOf(self, anchorX));
                if (vuabs(delta) <= 10.0f && !self->followFull)
                {
                    delta->x *= self->followX;
                    delta->y *= self->followY;
                    delta->z *= self->followZ;
                }
                else
                    flag = 1;
                self->anchorX = vector->x;
                self->anchorY = vector->y;
                self->anchorZ = vector->z;
            }
            loadVector(vf[1], lWMatrix.address);
            loadVector(vf[2], int(AddressOf(lWMatrix, m10).address));
            loadVector(vf[3], int(AddressOf(lWMatrix, m20).address));
            loadVector(vf[4], int(AddressOf(lWMatrix, m30).address));
            loadVector(vf[5], int(AddressOf(self, pinPullX).address));
            for (int point2 = 0; turn(point2 < self->columns); point2++)
            {
                for (int rows = 0; turn(rows < self->rows); rows++)
                {
                    if (flag)
                    {
                        Pointer<FVector>(rows * 256 + 0x70000000 + point2 * 16)->x += delta->x;
                        Pointer<FVector>(rows * 256 + 0x70000000 + point2 * 16)->y += delta->y;
                        Pointer<FVector>(rows * 256 + 0x70000000 + point2 * 16)->z += delta->z;
                    }
                    else if (self->anchorFrame)
                    {
                        loadVector(vf[13], int(AddressOf(self, rest[rows].points[point2]).address));
                        loadVector(vf[10], uint32_t(rows * 256 + 0x70000000 + point2 * 16));
                        loadVector(vf[11], int(AddressOf(self, vel[rows].points[point2]).address));
                        loadVector(vf[12], delta.address);
                        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[13], 0), 15);
                        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[13], 1), 15);
                        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[13], 2), 15);
                        vu0::madd(ctx, vf[23], acc, vf[4], vu0::bc(vf[13], 3), 15);
                        vu0::add(ctx, vf[10], vf[0], vu0::bc(vf[0], 0), 1);
                        vu0::add(ctx, vf[11], vf[0], vu0::bc(vf[0], 0), 1);
                        storeVector(vf[23], int(AddressOf(self, gap6110[rows * 256 + point2 * 16 + 5184]).address));
                        vu0::sub(ctx, vf[20], vf[23], vf[10], 15);
                        vu0::mul(ctx, acc, vf[12], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, vf[26], acc, vf[20], vf[5], 15);
                        vu0::mul(ctx, acc, vf[10], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, acc, acc, vf[11], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, vf[10], acc, vf[26], vu0::bc(vf[0], 3), 14);
                        vu0::mul(ctx, acc, vf[0], vu0::bc(vf[0], 0), 15);
                        vu0::msub(ctx, vf[11], acc, vf[26], vu0::bc(vf[0], 3), 14);
                        storeVector(vf[10], uint32_t(rows * 256 + 0x70000000 + point2 * 16));
                        storeVector(vf[11], int(AddressOf(self, vel[rows].points[point2]).address));
                    }
                    else
                    {
                        Pointer<FVector>(rows * 256 + 0x70000000 + point2 * 16)->x += self->vel[rows].points[point2].x;
                        Pointer<FVector>(rows * 256 + 0x70000000 + point2 * 16)->y += self->vel[rows].points[point2].y;
                        Pointer<FVector>(rows * 256 + 0x70000000 + point2 * 16)->z += self->vel[rows].points[point2].z;
                    }
                }
            }
            copyBytes(values, 0x2514c0, 16);
            int columns = ((uint32_t(self->columns << 4) >> 2) << 2) + 0x70001000;
            direction->y = 0.5f;
            direction->z = 0.5f;
            for (int i = 0; turn(i < self->columns - 1); i++)
            {
                Float y = 0.3f + 0.2f * (Float(i) / Float(self->columns));
                Pointer<FVector>(i * 16 + 0x70001000)->y = y;
                Pointer<FVector>(i * 16 + 0x70001000)->z = 1.0f - y;
            }
            for (int i = 0; turn(i < 4 && !flag); i++)
            {
                for (int point2 = 0; turn(point2 < self->columns - 1); point2++)
                {
                    for (int link = 0; turn(link < self->rows); link++)
                    {
                        if (link >= 2)
                        {
                            direction->x = 2.0f * self->links[link].points[point2].x;
                            StretchBind2(link * 256 + 0x70000000 + point2 * 16, ((link - 2) << 8) + 0x70000000 + point2 * 16, direction);
                        }
                        else
                            direction->x = 0.0f;
                        *Pointer<uint32_t>(point2 * 16 + 0x70001000) = self->links[link].points[point2].y.bits;
                        int n = link * 256 + 0x70000000;
                        StretchBind2(n + point2 * 16, n + ((point2 + 1) << 4), point2 * 16 + 0x70001000);
                    }
                }
                for (int rows = 0; turn(rows < self->rows); rows++)
                {
                    if (!self->anchorFrame)
                    {
                        int n = rows << 8;
                        sceVu0CopyVector(n + 0x70000000, self.address + n + 272);
                    }
                    else
                        *Pointer<Quad>(rows * 256 + 0x70000000) = *AddressOf(self, gap6110[rows * 256 + 5184]).as<Quad>();
                }
            }
            Pointer<CBound> bounds = self->bounds;
            if (bounds)
                CBound_UpDate(bounds);
            for (int point2 = 1; turn(point2 < self->columns); point2++)
            {
                for (int link = 0; turn(link < self->rows); link++)
                {
                    Pointer<CBound> bounds2 = self->bounds;
                    int flag2 = 0;
                    Float f = 0.0f;
                    vector2->z = 0.0f;
                    vector2->y = 0.0f;
                    vector2->x = 0.0f;
                    Float f2 = 0.0f;
                    while (turn(bounds2))
                    {
                        if (*AddressOf(self, gap6110[point2 * 4 + link * 64 + 4160]).as<uint32_t>() & (1 << (bounds2->word04 & 31)) && callAt<int>(*Pointer<uint32_t>(bounds2->vtable + 12), bounds2, (link << 8) + 0x70000000 + (point2 << 4), columns))
                        {
                            f += 1.0f;
                            sceVu0AddVector(vector2, vector2, columns);
                            f2 += asFloat(bounds2->word30);
                            flag2 = 1;
                        }
                        bounds2 = bounds2->word00;
                    }
                    if (flag2)
                    {
                        Pointer<FVector>(link * 256 + 0x70000000 + point2 * 16)->x = vector2->x / f;
                        Pointer<FVector>(link * 256 + 0x70000000 + point2 * 16)->y = vector2->y / f;
                        Pointer<FVector>(link * 256 + 0x70000000 + point2 * 16)->z = vector2->z / f;
                        self->links[link].points[point2].w = f2 / f;
                    }
                    else
                        self->links[link].points[point2].w = -1.0f;
                }
            }
            copyBytes(out, 0x2514d0, 16);
            for (int link = 0; turn(link < self->rows); link++)
            {
                Pointer<CWind> wind = self->wind;
                if (wind)
                {
                    CWind_GetWindNoise(wind, out);
                    sceVu0ScaleVector(out, out, self->windScale);
                }
                for (int point2 = 0; turn(point2 < self->columns); point2++)
                {
                    self->vel[link].points[point2].x += self->forceX + (Pointer<FVector>(link * 256 + 0x70000000 + point2 * 16)->x - self->prev[link].points[point2].x);
                    self->vel[link].points[point2].y += self->forceY + (Pointer<FVector>(link * 256 + 0x70000000 + point2 * 16)->y - self->prev[link].points[point2].y);
                    self->vel[link].points[point2].z += self->forceZ + (Pointer<FVector>(link * 256 + 0x70000000 + point2 * 16)->z - self->prev[link].points[point2].z);
                    sceVu0CopyVector(AddressOf(self, prev[link].points[point2]), link * 256 + 0x70000000 + point2 * 16);
                    sceVu0Normalize(direction, AddressOf(self, vel[link].points[point2]));
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(direction, AddressOf(self, normals[link].points[point2]));
                    if (sceVu0InnerProduct2 < 0.0f)
                        sceVu0InnerProduct2 *= -1.0f;
                    Float f = 0.6f + (1.0f - sceVu0InnerProduct2);
                    if (f > 1.0f)
                        f = 1.0f;
                    self->vel[link].points[point2].x += sceVu0InnerProduct2 * out->x;
                    self->vel[link].points[point2].y += sceVu0InnerProduct2 * out->y;
                    self->vel[link].points[point2].z += sceVu0InnerProduct2 * out->z;
                    self->vel[link].points[point2].x *= f;
                    self->vel[link].points[point2].y *= f;
                    self->vel[link].points[point2].z *= f;
                    if (flag)
                    {
                        self->vel[link].points[point2].x = 0.0f;
                        self->vel[link].points[point2].y = 0.0f;
                        self->vel[link].points[point2].z = 0.0f;
                    }
                    else
                    {
                        Float w = self->links[link].points[point2].w;
                        if (w > 0.0f)
                        {
                            self->vel[link].points[point2].x *= w;
                            self->vel[link].points[point2].y *= self->links[link].points[point2].w;
                            self->vel[link].points[point2].z *= self->links[link].points[point2].w;
                        }
                        if (Pointer<FVector>(point2 * 16 + (link * 256 + 0x70000000))->y <= floorY && self->floorOn)
                        {
                            Pointer<FVector>(point2 * 16 + (link * 256 + 0x70000000))->y = floorY;
                            self->vel[link].points[point2].x *= 0.4f;
                            self->vel[link].points[point2].z *= 0.4f;
                        }
                    }
                }
            }
            vector3->w = 0.0f;
            vector3->z = 0.0f;
            vector3->y = 0.0f;
            vector3->x = 0.0f;
            for (int columns2 = 0; turn(columns2 < self->columns); columns2++)
            {
                for (int rows = 0; turn(rows < self->rows); rows++)
                {
                    int n = rows + 1;
                    int n2 = rows - 1;
                    int n3 = columns2 - 1;
                    int n4 = columns2 + 1;
                    if (n2 < 0)
                        n2 = 0;
                    if (n3 < 0)
                        n3 = 0;
                    int rows2 = self->rows;
                    if (n >= rows2)
                        n = rows2 - 1;
                    int columns3 = self->columns;
                    if (n4 >= columns3)
                        n4 = columns3 - 1;
                    int n5 = columns2 << 4;
                    sceVu0SubVector(delta2, (n << 8) + 0x70000000 + n5, (rows << 8) + 0x70000000 + n5);
                    int n6 = columns2 << 4;
                    sceVu0SubVector(delta3, (n2 << 8) + 0x70000000 + n6, (rows << 8) + 0x70000000 + n6);
                    int n7 = (rows << 8) + 0x70000000;
                    sceVu0SubVector(delta4, n7 + (n3 << 4), n7 + (columns2 << 4));
                    int n8 = (rows << 8) + 0x70000000;
                    sceVu0SubVector(delta5, n8 + (n4 << 4), n8 + (columns2 << 4));
                    sceVu0OuterProduct(normal, delta5, delta2);
                    sceVu0OuterProduct(normal2, delta3, delta5);
                    sceVu0OuterProduct(normal3, delta4, delta3);
                    sceVu0OuterProduct(normal4, delta2, delta4);
                    sceVu0AddVector(vector3, normal, normal2);
                    sceVu0AddVector(vector3, vector3, normal3);
                    sceVu0AddVector(vector3, vector3, normal4);
                    sceVu0ScaleVector(vector3, vector3, self->normalScale);
                    sceVu0Normalize(AddressOf(self, normals[rows].points[columns2]), vector3);
                }
            }
            for (int rows = 0; turn(rows < self->rows); rows++)
            {
                for (int columns2 = 0; turn(columns2 < self->columns); columns2++)
                    *AddressOf(self, pos[rows].points[columns2]).as<Quad>() = *Pointer<Quad>(rows * 256 + 0x70000000 + columns2 * 16);
            }
        }
    }

    // CCloth::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_FUNCTION(0x13c530, "DrawVu1__6CClothFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CCloth_DrawVu12, (Pointer<CCloth> self, int vif1Packet, Pointer<FMatrix> matrix, int mgRenderInfo2, int a4, int a5, int a6, int a7))
    {
        CCloth_CreateVUData(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36));
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36);
        return CVisualVu1_DrawVu1(self, vif1Packet, matrix, mgRenderInfo2, a4, a5, a7, 0);
    }

    // CCloth::InitParam(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13c9b0, "InitParam__6CClothFv", void, CCloth_InitParam, (Pointer<CCloth> self))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x50);
        self->rows = 16;
        self->columns = 16;
        self->word34 = 1.0f;
        self->word20 = 0;
        self->word28 = 0;
        self->word24 = 0;
        self->anchorFrame = nullptr;
        self->word40 = 0;
        self->word00 = 0;
        self->wind = nullptr;
        self->windScale = 1.0f;
        self->floorY = 0.0f;
        self->anchorX = 0.0f;
        self->anchorY = 0.0f;
        self->anchorZ = 0.0f;
        self->pinPullX = 0x3dcccccd;
        self->pinPullY = 0x3dcccccd;
        self->pinPullZ = 0x3dcccccd;
        self->followX = 0.9f;
        self->followY = 0.4f;
        self->followZ = 0.9f;
        self->forceX = 0.0f;
        self->forceY = -0.1f;
        self->forceZ = 0.0f;
        self->normalScale = 1.0f;
        self->followFull = 0;
        self->floorOn = 1;
        copyBytes(vector, 0x251530, 16);
        int rows = 0;
        for (;;)
        {
            if (rows >= self->rows)
            {
                self->bounds = nullptr;
                self->byte94 = 0;
                return;
            }
            loopTurned();
            for (int columns = 0; turn(columns < self->columns); columns++)
            {
                *AddressOf(self, gap6110[columns * 4 + rows * 64 + 4160]).as<uint32_t>() = 65535;
                int n = self.address + (rows << 8) + (columns << 4);
                sceVu0CopyVector(n + 272, vector);
                sceVu0CopyVector(n + 4368, vector);
                sceVu0CopyVector(n + 8464, vector);
                sceVu0CopyVector(n + 12560, vector);
                sceVu0CopyVector(n + 16656, vector);
                sceVu0CopyVector(n + 20752, vector);
                sceVu0CopyVector(n + 24848, vector);
            }
            rows++;
        }
    }

    // CBound::InCheck(float *, float *): it calls sceVu0ApplyMatrix, vuabs.
    DC_FUNCTION(0x13d250, "InCheck__6CBoundFPfPf", int, CBound_InCheck, (Pointer<CBound> self, Pointer<FVector> vector, Pointer<FVector> vector2))
    {
        vector2->x = vector->x - self->centerX;
        vector2->y = vector->y - self->centerY;
        vector2->z = vector->z - self->centerZ;
        vector2->w = 0.0f;
        sceVu0ApplyMatrix(vector2, AddressOf(self, m00), vector2);
        Float x = vector2->x;
        Float sizeX = self->sizeX;
        if (x > sizeX)
            return 0;
        Float y = vector2->y;
        Float sizeY = self->sizeY;
        if (y > sizeY)
            return 0;
        Float z = vector2->z;
        Float sizeZ = self->sizeZ;
        if (z > sizeZ)
            return 0;
        if (x < -sizeX)
            return 0;
        if (y < -sizeY)
            return 0;
        if (z < -sizeZ)
            return 0;
        vector2->x = x * self->invSizeX;
        vector2->y *= self->invSizeY;
        vector2->z *= self->invSizeZ;
        Float vuabs2 = vuabs(vector2);
        if (vuabs2 >= 1.0f)
            return 0;
        if (0.0f == vuabs2)
        {
            vector2->x = self->sizeX;
            vector2->y = self->sizeY;
            vector2->z = self->sizeZ;
        }
        else
        {
            vector2->x = vector2->x * self->sizeX / vuabs2;
            vector2->y = vector2->y * self->sizeY / vuabs2;
            vector2->z = vector2->z * self->sizeZ / vuabs2;
        }
        vector2->w = 0.0f;
        sceVu0ApplyMatrix(vector2, AddressOf(self, gap034[12]), vector2);
        vector2->x += self->centerX;
        vector2->y += self->centerY;
        vector2->z += self->centerZ;
        vector2->w = 1.0f;
        return 1;
    }

    // CBound::SetDir(CFrame *, float *, float *, float *, float, float): it calls CBound::ChangeDir.
    DC_FUNCTION(0x13d4c0, "SetDir__6CBoundFP6CFramePfPfPfff", void, CBound_SetDir3, (Pointer<CBound> self, Pointer<CFrame> frame2, Pointer<Float> a2, Pointer<Float> a3, Pointer<Float> a4, Float sizeX, Float sizeY))
    {
        self->attached = Pointer<CFrame>(1);
        self->frame = frame2;
        self->frame2 = nullptr;
        CBound_ChangeDir(self, a2, a3, a4);
        Float sizeZ = self->sizeZ;
        self->sizeX = sizeX;
        self->sizeY = sizeY;
        self->sizeZ = sizeZ;
        if (self->sizeX > 0.0f)
            self->invSizeX = 1.0f / sizeX;
        if (self->sizeY > 0.0f)
            self->invSizeY = 1.0f / sizeY;
        if (self->sizeZ <= 0.0f)
            return;
        self->invSizeZ = 1.0f / sizeZ;
    }

    // CBound::ChangeDir(float *, float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13d5c0, "ChangeDir__6CBoundFPfPfPf", void, CBound_ChangeDir, (Pointer<CBound> self, Pointer<Float> a1, Pointer<Float> a2, Pointer<Float> a3))
    {
        sceVu0CopyVector(AddressOf(self, endAX), a1);
        sceVu0CopyVector(AddressOf(self, endBX), a2);
        sceVu0CopyVector(AddressOf(self, gap110[0]), a3);
    }

    // CBound::UpDateDir(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0SubVector, sceVu0CopyVector,
    // CBound::SetDir.
    DC_FUNCTION(0x13d630, "UpDateDir__6CBoundFv", void, CBound_UpDateDir, (Pointer<CBound> self))
    {
        Frame<0xa0> frame;
        Pointer<FVector> delta(frame + 0x20);
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        Pointer<FVector> at2(frame + 0x50);
        Pointer<FMatrix> lWMatrix(frame + 0x60);
        Pointer<CFrame> frame2 = self->frame;
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, lWMatrix);
            sceVu0ApplyMatrix(vector, lWMatrix, AddressOf(self, endAX));
            sceVu0ApplyMatrix(vector2, lWMatrix, AddressOf(self, endBX));
            self->upW = 0;
            sceVu0ApplyMatrix(at2, lWMatrix, AddressOf(self, gap110[0]));
            sceVu0SubVector(delta, vector, vector2);
            self->centerX = (vector->x + vector2->x) / 2.0f;
            self->centerY = (vector->y + vector2->y) / 2.0f;
            self->centerZ = (vector->z + vector2->z) / 2.0f;
        }
        else
        {
            sceVu0CopyVector(at2, AddressOf(self, gap110[0]));
            sceVu0SubVector(delta, AddressOf(self, endAX), AddressOf(self, endBX));
            self->centerX = (self->endAX + self->endBX) / 2.0f;
            self->centerY = (self->endAY + self->endBY) / 2.0f;
            self->centerZ = (self->endAZ + self->endBZ) / 2.0f;
        }
        CBound_SetDir2(self, delta, at2);
        Float sizeZ = self->sizeZ;
        Float sizeY = self->sizeY;
        Float sizeX = self->sizeX;
        self->sizeX = sizeX;
        self->sizeY = sizeY;
        self->sizeZ = sizeZ;
        if (self->sizeX > 0.0f)
            self->invSizeX = 1.0f / sizeX;
        if (self->sizeY > 0.0f)
            self->invSizeY = 1.0f / sizeY;
        if (self->sizeZ <= 0.0f)
            return;
        self->invSizeZ = 1.0f / sizeZ;
    }

    // CBound::SetDir(float *): it calls sceVu0Normalize, vuabs, sceVu0UnitMatrix, sceVu0TransposeMatrix.
    DC_FUNCTION(0x13d8a0, "SetDir__6CBoundFPf", void, CBound_SetDir, (Pointer<CBound> self, Pointer<Float> a1))
    {
        sceVu0Normalize(AddressOf(self, dirX), a1);
        int n = int(AddressOf(self, dirX).address);
        Float vuabs2 = vuabs(n);
        Float dirY = self->dirY;
        self->dirY = 0.0f;
        Float vuabs3 = vuabs(n);
        self->dirY = dirY;
        Float m20 = 0.0f;
        Float m00;
        if (0.0f == vuabs3)
            m00 = 1.0f;
        else
        {
            m00 = self->dirZ / vuabs3;
            m20 = -self->dirX / vuabs3;
        }
        if (0.0f == vuabs2)
            vuabs2 = 1.0f;
        Float f = vuabs3 / vuabs2;
        Float dirY2 = self->dirY / vuabs2;
        sceVu0UnitMatrix(AddressOf(self, m00));
        self->m00 = m00;
        self->m01 = -m20 * dirY2;
        self->m02 = m20 * f;
        self->m03 = 0;
        self->m10 = 0;
        self->m11 = -f;
        self->m12 = -dirY2;
        self->m13 = 0;
        self->m20 = m20;
        self->m21 = m00 * dirY2;
        self->m22 = -m00 * f;
        self->m23 = 0;
        sceVu0TransposeMatrix(AddressOf(self, gap034[12]), AddressOf(self, m00));
    }

    // CBound::UpDateDirPos(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector, sceVu0SubVector,
    // sceVu0ScaleVector, sceVu0AddVector, CBound::SetDir.
    DC_FUNCTION(0x13d9f0, "UpDateDirPos__6CBoundFv", void, CBound_UpDateDirPos, (Pointer<CBound> self))
    {
        Frame<0xb0> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x20);
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> delta2(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        if (self->frame)
        {
            self->endAW = 1.0f;
            CFrame_GetLWMatrix(self->frame, lWMatrix);
            sceVu0ApplyMatrix(delta, lWMatrix, AddressOf(self, endAX));
        }
        else
            sceVu0CopyVector(delta, AddressOf(self, endAX));
        if (self->frame2)
        {
            self->endBW = 1.0f;
            CFrame_GetLWMatrix(self->frame2, lWMatrix);
            sceVu0ApplyMatrix(vector, lWMatrix, AddressOf(self, endBX));
        }
        else
            sceVu0CopyVector(vector, AddressOf(self, endBX));
        self->centerX = 0.5f * (delta->x + vector->x);
        self->centerY = 0.5f * (delta->y + vector->y);
        self->centerZ = 0.5f * (delta->z + vector->z);
        sceVu0SubVector(delta2, vector, delta);
        sceVu0ScaleVector(vector2, delta2, 0.5f * (self->stretchA - 1.0f));
        sceVu0ScaleVector(vector3, delta2, 0.5f * (self->stretchB - 1.0f));
        sceVu0AddVector(vector, vector, vector2);
        sceVu0SubVector(delta, delta, vector3);
        sceVu0SubVector(delta2, vector, delta);
        Float sizeZ = self->sizeZ;
        Float sizeY = self->sizeY;
        Float sizeX = self->sizeX;
        self->sizeX = sizeX;
        self->sizeY = sizeY;
        self->sizeZ = sizeZ;
        if (self->sizeX > 0.0f)
            self->invSizeX = 1.0f / sizeX;
        if (self->sizeY > 0.0f)
            self->invSizeY = 1.0f / sizeY;
        if (self->sizeZ > 0.0f)
            self->invSizeZ = 1.0f / sizeZ;
        CBound_SetDir(self, delta2);
    }

    // CBound::InitParam(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13dcf0, "InitParam__6CBoundFv", void, CBound_InitParam, (Pointer<CBound> self))
    {
        self->centerX = 0.0f;
        self->centerY = 0.0f;
        self->centerZ = 0.0f;
        self->centerW = 1.0f;
        self->word00 = nullptr;
        self->word04 = 0;
        self->word30 = Float(0.5f).bits;
        self->frame2 = nullptr;
        self->frame = nullptr;
        sceVu0CopyVector(AddressOf(self, endAX), AddressOf(self, centerX));
        sceVu0CopyVector(AddressOf(self, endBX), AddressOf(self, centerX));
        self->stretchB = 1.0f;
        self->stretchA = 1.0f;
    }

    // CBound::Sizeof(): a leaf (no calls).
    DC_FUNCTION(0x13de90, "Sizeof__6CBoundFv", int, CBound_Sizeof, (Pointer<CBound> self))
    {
        return 304;
    }

    // CMap::SetObject(int, CFrameVu1 *, int, int): it calls CObjectFrame::SetFrame.
    DC_FUNCTION(0x143870, "SetObject__4CMapFiP9CFrameVu1ii", int, CMap_SetObject2, (Pointer<CMap> self, int object, Pointer<CFrameVu1> frames, int category, int index))
    {
        if (object >= 10 || object < 0)
            return 0;
        self->objects[object].index = index;
        self->objects[object].category = category;
        Pointer<CMapObject> mapObject = AddressOf(self, objects[object]);
        CObjectFrame_SetFrame(mapObject, frames, 0);
        return mapObject.address;
    }

    // CMap::SetObject(CFrameVu1 *, int, int): it calls CMap::SetObject.
    DC_FUNCTION(0x1438f0, "SetObject__4CMapFP9CFrameVu1ii", Pointer<CMapObject>, CMap_SetObject, (Pointer<CMap> self, Pointer<CFrameVu1> frames, int category, int index))
    {
        int object;
        for (object = 0; turn(object < 10); object++)
        {
            if (self->objects[object].index < 0)
                break;
        }
        if (object == 10)
            return nullptr;
        return Pointer<CMapObject>(CMap_SetObject2(self, object, frames, category, index));
    }

    // CMap::GetObject(int): a leaf (no calls).
    DC_FUNCTION(0x143980, "GetObject__4CMapFi", Pointer<CMapObject>, CMap_GetObject, (Pointer<CMap> self, int opMdsListA))
    {
        if (opMdsListA < 10 && opMdsListA >= 0)
            return AddressOf(self, objects[opMdsListA]);
        return nullptr;
    }

    // CMap::Draw(): a leaf (no calls).
    DC_FUNCTION(0x1439c0, "Draw__4CMapFv", void, CMap_Draw, (Pointer<CMap> self))
    {
        for (int object = 0; turn(object < 10); object++)
        {
            int category = self->objects[object].category;
            if (category >= 0)
            {
                if (self->categories[category].lodDistance0 > 0.0f && self->drawFlag)
                    self->objects[object].vtable->drawLOD(AddressOf(self, objects[object]), AddressOf(self, categories[category]), self->categories[category].lodFirst, self->categories[category].lodLast, 0);
                else
                    self->objects[object].vtable->draw(AddressOf(self, objects[object]));
            }
        }
    }

    // CMap::Initialize(): it calls CMapObject::Initialize.
    DC_FUNCTION(0x143aa0, "Initialize__4CMapFv", void, CMap_Initialize, (Pointer<CMap> self))
    {
        for (int category = 0; turn(category < 16); category++)
        {
            self->categories[category].lodDistance0 = -1.0f;
            self->categories[category].lodFirst = 0;
            self->categories[category].lodLast = 3;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 10)
            {
                self->drawFlag = 1;
                return;
            }
            loopTurned();
            CMapObject_Initialize(AddressOf(self, objects[i]));
            i++;
        }
    }

    // CSound::GetSeInfTbl(): a leaf (no calls).
    DC_FUNCTION(0x143b60, "GetSeInfTbl__6CSoundFv", Pointer<uint16_t>, CSound_GetSeInfTbl, (int self))
    {
        return se_inf_tbl.as<uint16_t>();
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x15fd30, "SkipSpace__FR9input_str", int, SkipSpace3, (Pointer<InputText> inputText))
    {
        int text = inputText->text;
        int pos;
        for (pos = inputText->pos; turn(pos < inputText->size); pos++)
        {
            if (CheckChar3(int8_t(*Pointer<uint8_t>(text + pos))))
                break;
        }
        inputText->pos = pos;
        if (pos >= inputText->size)
            return 0;
        return 1;
    }

    // PreProcess(input_str &): a leaf (no calls).
    DC_FUNCTION(0x15fe30, "PreProcess__FR9input_str", void, PreProcess2, (Pointer<InputText> inputText))
    {
        int text = inputText->text;
        int size = 0;
        while (turn(size < inputText->size))
        {
            if (*Pointer<uint8_t>(text + size) == 47 && *Pointer<uint8_t>(text + size + 1) == 47)
            {
                while (turn(size < inputText->size))
                {
                    int n = *Pointer<uint8_t>(text + size);
                    if (n == 10 || n == 13)
                        break;
                    *Pointer<uint8_t>(text + size) = 32;
                    size++;
                }
            }
            if (*Pointer<uint8_t>(text + size) == 47 && *Pointer<uint8_t>(text + size + 1) == 42)
            {
                for (;;)
                {
                    if (size >= inputText->size)
                        goto L1;
                    loopTurned();
                    if (*Pointer<uint8_t>(text + size) == 42 && *Pointer<uint8_t>(text + size + 1) == 47)
                        break;
                    *Pointer<uint8_t>(text + size) = 32;
                    size++;
                }
                *Pointer<uint8_t>(text + size) = 32;
                *Pointer<uint8_t>(text + size + 1) = 32;
            }
            else
                size++;
        L1:
            ;
        }
    }

    // CNPCharacter::SetWait(int): it calls CNPCharacter::GetNextSeq.
    DC_FUNCTION(0x156410, "SetWait__12CNPCharacterFi", void, CNPCharacter_SetWait, (Pointer<CNPCharacter> self, int waitFrames))
    {
        Pointer<NpcSeq> nextSeq = CNPCharacter_GetNextSeq(self);
        nextSeq->kind = 2;
        nextSeq->waitFrames = waitFrames;
    }

    // CNPCharacter::GetNextSeq(): a leaf (no calls).
    DC_FUNCTION(0x156470, "GetNextSeq__12CNPCharacterFv", Pointer<NpcSeq>, CNPCharacter_GetNextSeq, (Pointer<CNPCharacter> self))
    {
        int seqNext = self->seqNext;
        Pointer<NpcSeq> npcSeq = AddressOf(self, seqs[seqNext]);
        self->seqNext = seqNext + 1;
        if (int(self->seqNext) < 8)
            return npcSeq;
        self->seqNext = 0;
        return npcSeq;
    }

    // CNPCharacter::GetNowSeq(): a leaf (no calls).
    DC_FUNCTION(0x1564b0, "GetNowSeq__12CNPCharacterFv", Pointer<NpcSeq>, CNPCharacter_GetNowSeq, (Pointer<CNPCharacter> self))
    {
        int seqNow = self->seqNow;
        return AddressOf(self, seqs[seqNow]);
    }

    // CNPCharacter::NextSeq(): it calls CNPCharacter::GetNowSeq, CNPCharacter::CheckSeq.
    DC_FUNCTION(0x1564d0, "NextSeq__12CNPCharacterFv", void, CNPCharacter_NextSeq, (Pointer<CNPCharacter> self))
    {
        CNPCharacter_GetNowSeq(self)->kind = 0;
        if (!CNPCharacter_CheckSeq(self))
            return;
        self->seqNow++;
        if (int(self->seqNow) < 8)
            return;
        self->seqNow = 0;
    }

    // CNPCharacter::Draw(): it calls MGGetAmbient, sceVu0CopyVector, MGSetAmbient, CCharacter::Draw.
    DC_FUNCTION(0x156540, "Draw__12CNPCharacterFv", void, CNPCharacter_Draw, (Pointer<CNPCharacter> self))
    {
        Frame<0x40> frame;
        Pointer<FVector> color2(frame + 0x20);
        Pointer<FVector> color3(frame + 0x30);
        if (!self->on)
            return;
        if (!self->rootFrame)
            return;
        if (self->fade <= 0.0f)
            return;
        MGGetAmbient(color2);
        sceVu0CopyVector(color3, color2);
        color3->x += self->ambientR;
        color3->y += self->ambientG;
        color3->z += self->ambientB;
        color3->w = self->fade;
        MGSetAmbient(color3);
        CCharacter_Draw(self);
        MGSetAmbient(color2);
    }

    // CMapObject::FrameObjectOnOff(char *, int): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x157590, "FrameObjectOnOff__10CMapObjectFPci", void, CMapObject_FrameObjectOnOff, (Pointer<CMapObject> self, Pointer<char> a1, int drawFlags))
    {
        if (!a1)
            return;
        for (int frame2 = 0; turn(frame2 < 4); frame2++)
        {
            Pointer<CFrame> frames = self->frames[frame2];
            if (frames)
            {
                Pointer<CFrame> frame3 = CFrame_SearchFrame(frames, a1);
                if (frame3)
                    frame3->attr.drawFlags = drawFlags;
            }
        }
        Pointer<CFrame> shadowFrame = self->shadowFrame;
        if (shadowFrame)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(shadowFrame, a1);
            if (frame2)
                frame2->attr.drawFlags = drawFlags;
        }
        Pointer<CFrame> shadeFrame = self->shadeFrame;
        if (shadeFrame)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(shadeFrame, a1);
            if (frame2)
                frame2->attr.drawFlags = drawFlags;
        }
        Pointer<CFrame> collisionFrame = self->collisionFrame;
        if (collisionFrame)
        {
            Pointer<CFrame> frame2 = CFrame_SearchFrame(collisionFrame, a1);
            if (frame2)
                frame2->collisionFlags = Pointer<CFrame>(drawFlags);
        }
        Pointer<CFrame> collisionFrame2 = self->collisionFrame2;
        if (!collisionFrame2)
            return;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(collisionFrame2, a1);
        if (!frame2)
            return;
        frame2->collisionFlags = Pointer<CFrame>(drawFlags);
    }

    // CMapObject::Draw(): it calls CObjectFrame::Draw.
    DC_FUNCTION(0x1576c0, "Draw__10CMapObjectFv", void, CMapObject_Draw, (Pointer<CMapObject> self))
    {
        if (!self->shown)
            return;
        if (self->index < 0)
            return;
        CObjectFrame_Draw(self);
    }

    // CMapObject::DrawLOD(float *, int, int, int *): it calls CObjectFrame::DrawLOD.
    DC_FUNCTION(0x157700, "DrawLOD__10CMapObjectFPfiiPi", void, CMapObject_DrawLOD, (Pointer<CMapObject> self, Pointer<Float> a1, int a2, int a3, Pointer<int> out))
    {
        Frame<0x30> frame;
        Pointer<int> out2(frame + 0x2c);
        if (!self->shown)
            return;
        if (self->index < 0)
            return;
        CObjectFrame_DrawLOD(self, a1, a2, a3, out2);
        if (!out)
            return;
        *out = *out2;
    }

    // set2DSprite(sceVif1Packet *, CTexture *, RECT *, RECT *, unsigned char): it calls set2DSprite.
    DC_FUNCTION(0x15f090, "set2DSprite__FP13sceVif1PacketP8CTextureP4RECTP4RECTUc", void, set2DSprite4, (int vif1Packet, Pointer<CTexture> texture, Pointer<ScreenRect> screenRect, Pointer<ScreenRect> screenRect2, int alpha))
    {
        Frame<0x30> frame;
        Pointer<IntRect> intRect(frame + 0x20);
        int height = screenRect2->height;
        int width = screenRect2->width;
        int y = screenRect2->y;
        *intRect = {screenRect2->x, y, width, height};
        int height2 = screenRect->height;
        int width2 = screenRect->width;
        int y2 = screenRect->y;
        set2DSprite3(vif1Packet, texture, Rect(screenRect->x, y2, width2, height2), intRect, alpha);
    }

    // CScriptInterpreter::GetNextTAG(): it calls CScriptInterpreter::ControlCode, CScriptInterpreter::SearchCommand,
    // CScriptInterpreter::GetArg, printf.
    DC_FUNCTION(0x15f100, "GetNextTAG__18CScriptInterpreterFv", int, CScriptInterpreter_GetNextTAG, (Pointer<CScriptInterpreter> self))
    {
        if (!self->tags)
            return -1;
        int command;
        for (;;)
        {
            if (!CScriptInterpreter_ControlCode(self))
                return -1;
            if (!CScriptInterpreter_SearchCommand(self, AddressOf(self, command)))
                return -1;
            command = self->command;
            if (command < self->tagCount)
            {
                if (command >= 0)
                    break;
                loopTurned();
            }
            else
                loopTurned();
        }
        Pointer<int> tags = self->tags;
        if (tags[command * 25 + 1] >= 0)
        {
            int arg = CScriptInterpreter_GetArg(self, tags + command * 25 + 1);
            if (!arg)
                return -1;
            if (arg < 0)
            {
                printf(0x29a028 /* "error at " */);
                printf(0x29a038 /* "%s\n" */, self->tags[self->command * 25]);
                do
                {
                } while (turn(true));
            }
        }
        return self->command;
    }

    // CScriptInterpreter::SetTAG(TAG_PARAM *, int): a leaf (no calls).
    DC_FUNCTION(0x15f250, "SetTAG__18CScriptInterpreterFP9TAG_PARAMi", void, CScriptInterpreter_SetTAG, (Pointer<CScriptInterpreter> self, int tags, int tagCount))
    {
        self->tags = Pointer<int>(tags);
        self->tagCount = tagCount;
    }

    // CScriptInterpreter::SetFunction(SPI_FUNC_PARAM *, int): a leaf (no calls).
    DC_FUNCTION(0x15f260, "SetFunction__18CScriptInterpreterFP14SPI_FUNC_PARAMi", void, CScriptInterpreter_SetFunction, (Pointer<CScriptInterpreter> self, int functions, int functionCount))
    {
        self->functions = Pointer<int>(functions);
        self->functionCount = functionCount;
    }

    // CScriptInterpreter::SetScript(char *, int): it calls PreProcess.
    DC_FUNCTION(0x15f270, "SetScript__18CScriptInterpreterFPci", void, CScriptInterpreter_SetScript, (Pointer<CScriptInterpreter> self, Pointer<char> script, int scriptSize))
    {
        self->script = script;
        self->scriptSize = scriptSize;
        self->readPos = 0;
        self->bufferUsed = 0;
        self->command = -1;
        PreProcess2(self);
    }

    // CScriptInterpreter::ControlCode(): it calls SkipSpace, memcmp, printf, CScriptInterpreter::CallFunction.
    DC_FUNCTION(0x15f2f0, "ControlCode__18CScriptInterpreterFv", int, CScriptInterpreter_ControlCode, (Pointer<CScriptInterpreter> self))
    {
        Frame<0x40> frame;
        Pointer<int> out(frame + 0x3c);
        if (!SkipSpace3(self))
            return 0;
        int n = 1;
        if (!memcmp(self->script + self->readPos, 0x29a040 /* "if" */, 2))
        {
            n = 2;
            printf(0x29a048 /* "if\n" */);
        }
        if (n == 1)
            return 1;
        int script;
        do
        {
            int readPos = self->readPos;
            script = uint8_t(self->script[readPos]);
            self->readPos = readPos + 1;
            if (self->scriptSize < self->readPos)
                return 0;
        } while (turn(script != 40));
        if (!CScriptInterpreter_CallFunction(self, out))
            return 0;
        if (!*out)
        {
            int script2;
            do
            {
                int readPos = self->readPos;
                script2 = uint8_t(self->script[readPos]);
                self->readPos = readPos + 1;
                if (self->scriptSize < self->readPos)
                    return 0;
            } while (turn(script2 != 125));
        }
        return n;
    }

    // CScriptInterpreter::CallFunction(int *): it calls SkipSpace, CheckChar, strcmp, strcpy, strlen, atoi, atof,
    // dptofp.
    DC_FUNCTION(0x15f470, "CallFunction__18CScriptInterpreterFPi", int, CScriptInterpreter_CallFunction, (Pointer<CScriptInterpreter> self, Pointer<int> out))
    {
        Frame<0x2e0> frame;
        Pointer<ScriptCallFunctionFrame> scriptCallFunctionFrame(frame + 0x0);
        Pointer<uint8_t> bytes2(frame + 0x0);
        if (!SkipSpace3(self))
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            int readPos = self->readPos;
            int name = uint8_t(self->script[readPos]);
            self->readPos = readPos + 1;
            if (self->scriptSize < self->readPos)
                return 0;
            if (name == 41)
                break;
            if (name != 40 && name != 44)
            {
                if (!CheckChar3(int8_t(name)))
                    loopTurned();
                else
                {
                    Pointer<ScriptCallFunctionFrame>(i + bytes2.address)->name[0] = name;
                    i++;
                    loopTurned();
                }
            }
            else
            {
                Pointer<ScriptCallFunctionFrame>(i + bytes2.address)->name[0] = 0;
                i++;
                i2++;
                loopTurned();
            }
        }
        Pointer<ScriptCallFunctionFrame>(i + bytes2.address)->name[0] = 0;
        Pointer<ScriptCallFunctionFrame>(i + bytes2.address)->name[1] = 0;
        if (!self->functions)
            return -1;
        Pointer<int> words(nullptr);
        for (int functionCount = 0; turn(functionCount < self->functionCount); functionCount++)
        {
            if (!strcmp(self->functions[functionCount * 26], AddressOf(scriptCallFunctionFrame, name[0])))
            {
                words = self->functions + functionCount * 26;
                break;
            }
        }
        if (!words)
            return -1;
        int i3;
        for (i3 = 0; turn(words[i3 + 1] >= 0); i3++)
        {
        }
        if (i3 != i2 || i2 >= 24)
            return -1;
        int i4 = 0;
        Pointer<Float> argPlaces(self.address + self->bufferUsed + 24);
        int i5 = frame + 0x80;
        int argPlace = 0;
        for (;;)
        {
            if (argPlace >= i2)
            {
                *out = callAt<int>(words[25], frame + 0x280);
                return 1;
            }
            loopTurned();
            int strlen2 = 0;
            Pointer<uint8_t> bytes;
            do
            {
                bytes = Pointer<uint8_t>(i5);
                i5++;
            } while (turn(*bytes));
            scriptCallFunctionFrame->argPlaces[argPlace] = argPlaces;
            switch (words[argPlace + 1])
            {
            case 0:
                strcpy(argPlaces, i5);
                strlen2 = ((strlen(i5) >> 2) + 1) << 2;
                break;
            case 1:
                argPlaces->bits = atoi(i5);
                strlen2 = 4;
                break;
            case 2:
                *argPlaces = dptofp(atof(i5));
                strlen2 = 4;
                break;
            }
            argPlaces = Pointer<Float>(argPlaces.address + strlen2);
            i4 += strlen2;
            argPlace++;
        }
    }

    // CScriptInterpreter::GetArg(int *): it calls SkipSpace, CheckChar, strcpy, strlen, atoi, atof, dptofp.
    DC_FUNCTION(0x15f790, "GetArg__18CScriptInterpreterFPi", int, CScriptInterpreter_GetArg, (Pointer<CScriptInterpreter> self, Pointer<int> a1))
    {
        Frame<0x1a0> frame;
        Pointer<ScriptGetArgFrame> scriptGetArgFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        if (!SkipSpace3(self))
            return 0;
        int i;
        for (i = 0; turn(a1[i] >= 0); i++)
        {
        }
        int i2 = 0;
        for (int i3 = 0; turn(i3 < i); i3++)
        {
            *Pointer<uint32_t>(i3 * 4 + self.address + 1060) = self.address + i2 + 1156;
            int i4 = 0;
            if (!SkipSpace3(self))
                return 0;
            int readPos = self->readPos;
            int token = uint8_t(self->script[readPos]);
            self->readPos = readPos + 1;
            if (self->scriptSize < self->readPos)
                return 0;
            if (token != 44)
            {
                scriptGetArgFrame->token[0] = token;
                i4 = 1;
            }
            else if (!SkipSpace3(self))
                return 0;
            do
            {
                int readPos2 = self->readPos;
                int token2 = uint8_t(self->script[readPos2]);
                self->readPos = readPos2 + 1;
                if (self->scriptSize < self->readPos)
                    return 0;
                if (token2 == 44 || !CheckChar3(int8_t(token2)))
                    break;
                Pointer<ScriptGetArgFrame>(i4 + bytes.address)->token[0] = token2;
                i4++;
            } while (turn(true));
            Pointer<ScriptGetArgFrame>(i4 + bytes.address)->token[0] = 0;
            int n = a1[i3];
            if (n != 2)
            {
                int i5 = 1;
                if (n != 1)
                {
                    if (n)
                        return -1;
                    if (scriptGetArgFrame->token[0] != 34)
                        return -1;
                    do
                    {
                        int token2 = scriptGetArgFrame->token[i5];
                        if (token2 == 34)
                            break;
                        if (!token2)
                            return -1;
                        i5++;
                    } while (turn(true));
                    scriptGetArgFrame->token[i5] = 0;
                    strcpy(*Pointer<uint32_t>(i3 * 4 + self.address + 1060), AddressOf(scriptGetArgFrame, token[1]));
                    i2 += (((strlen(*Pointer<uint32_t>(i3 * 4 + self.address + 1060)) + 1) >> 2) + 1) << 2;
                }
                else
                {
                    int i6 = 0;
                    for (;;)
                    {
                        int token2 = Pointer<ScriptGetArgFrame>(i6 + bytes.address)->token[0];
                        if (!token2)
                            break;
                        loopTurned();
                        int n2 = int8_t(token2);
                        if ((n2 < 48 || n2 >= 58) && n2 != 45)
                            return -1;
                        i6++;
                    }
                    int n2 = atoi(AddressOf(scriptGetArgFrame, token[0]));
                    *Pointer<uint32_t>(*Pointer<uint32_t>(i3 * 4 + self.address + 1060)) = n2;
                    i2 += 4;
                }
            }
            else
            {
                int i5 = 0;
                for (;;)
                {
                    int token2 = Pointer<ScriptGetArgFrame>(i5 + bytes.address)->token[0];
                    if (!token2)
                        break;
                    loopTurned();
                    int n2 = int8_t(token2);
                    if ((n2 < 48 || n2 >= 58) && n2 != 46 && n2 != 45)
                        return -1;
                    i5++;
                }
                Float dptofp2 = dptofp(atof(AddressOf(scriptGetArgFrame, token[0])));
                *Pointer<uint32_t>(*Pointer<uint32_t>(i3 * 4 + self.address + 1060)) = dptofp2.bits;
                i2 += 4;
            }
        }
        return 1;
    }

    // CScriptInterpreter::SearchCommand(int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x15fb80, "SearchCommand__18CScriptInterpreterFPi", int, CScriptInterpreter_SearchCommand, (Pointer<CScriptInterpreter> self, Pointer<int> out))
    {
        Frame<0x150> frame;
        Pointer<uint8_t> bytes(frame + 0x50);
        if (!SkipSpace3(self))
            return 0;
        int i = 0;
        do
        {
            int readPos = self->readPos;
            int c = uint8_t(self->script[readPos]);
            self->readPos = readPos + 1;
            if (self->scriptSize < self->readPos)
                return 0;
            if (!CheckChar3(int8_t(c)))
                break;
            bytes[i] = c;
            i++;
        } while (turn(true));
        bytes[i] = 0;
        int n = int8_t(bytes[0]);
        if (n < 65 || n >= 91)
        {
            *out = -1;
            return 1;
        }
        for (int tagCount = 0; turn(tagCount < self->tagCount); tagCount++)
        {
            if (!strcmp(self->tags[tagCount * 25], bytes))
            {
                *out = tagCount;
                return 1;
            }
        }
        if (!strcmp(bytes, 0x29a050 /* "end" */))
            return 0;
        *out = -1;
        return 1;
    }

    // EdGetLYf(int): it calls check_key_mode, CGamePad::GetLYf.
    DC_FUNCTION(0x1698f0, "EdGetLYf__Fi", Float, EdGetLYf, (int buttons))
    {
        if (check_key_mode(buttons))
            return CGamePad_GetLYf(GamePad);
        return Float(0.0f);
    }

    // EdPadOn(int, int): it calls check_key_mode, CGamePad::On.
    DC_FUNCTION(0x169940, "EdPadOn__Fii", int, EdPadOn, (int buttons, int buttons2))
    {
        if (check_key_mode(buttons2))
            return CGamePad_On(GamePad, buttons);
        return 0;
    }

    // GetRXf(): it calls keylock, EdGetRXf.
    DC_FUNCTION(0x1699f0, "GetRXf__Fv", Float, GetRXf, ())
    {
        if (keylock())
            return Float(0.0f);
        return EdGetRXf(1);
    }

    // GetRYf(): it calls keylock, EdGetRYf.
    DC_FUNCTION(0x169a30, "GetRYf__Fv", Float, GetRYf, ())
    {
        if (keylock())
            return Float(0.0f);
        return EdGetRYf(1);
    }

    // GetLXf(): it calls keylock, EdGetLXf.
    DC_FUNCTION(0x169a70, "GetLXf__Fv", Float, GetLXf, ())
    {
        if (keylock())
            return Float(0.0f);
        return EdGetLXf(1);
    }

    // GetLYf(): it calls keylock, EdGetLYf.
    DC_FUNCTION(0x169ab0, "GetLYf__Fv", Float, GetLYf, ())
    {
        if (keylock())
            return Float(0.0f);
        return EdGetLYf(1);
    }

    // PadOn(int): it calls keylock, EdPadOn.
    DC_FUNCTION(0x169af0, "PadOn__Fi", int, PadOn, (int buttons))
    {
        if (keylock())
            return 0;
        return EdPadOn(buttons, 1);
    }

    // PadDown(int): it calls keylock, EdPadDown.
    DC_FUNCTION(0x169b30, "PadDown__Fi", int, PadDown, (int a0))
    {
        if (keylock())
            return 0;
        return EdPadDown(a0, 1);
    }

    // CameraAutoMove(CCameraFollow *, CCPoly *, float *, float, float): it calls CCamera::GetRef, DistVector,
    // CCameraFollow::SetDistance, CCameraFollow::GetDistance, atan2f, CCameraFollow::SetAngle, CCameraFollow::AddAngle,
    // CCameraFollow::AddHeight.
    DC_FUNCTION(0x169b70, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", void, CameraAutoMove, (Pointer<CCameraFollow> cameraFollow, int a1, Pointer<Float> hitPoint, Float distVector, Float distVector2))
    {
        Frame<0x60> frame;
        Pointer<FVector> ref(frame + 0x40);
        Pointer<FVector> vector(frame + 0x50);
        CCamera_GetRef(cameraFollow, ref);
        vector->x = *hitPoint - ref->x;
        vector->z = hitPoint[2] - ref->z;
        vector->y = 0.0f;
        CCameraFollow_SetDistance(cameraFollow, 0.1f + DistVector(vector));
        Float f = 0.0f;
        Float distance = CCameraFollow_GetDistance(cameraFollow);
        Float f2 = distance - asFloat(*camera_near_dist);
        if (f2 < 0.0f)
            f = -f2 / 10.0f;
        if (f2 > 0.0f)
            f = f2 / 15.0f;
        if (f > 2.0f)
            f = 2.0f;
        if (f < 0.05f)
            f = 0.05f;
        if (f2 < 0.0f)
            f *= 2.0f;
        CCameraFollow_SetAngle(cameraFollow, atan2f(vector->x, vector->z));
        if (distVector < distVector2)
            CCameraFollow_AddAngle(cameraFollow, 0.2f * -f);
        else
            CCameraFollow_AddAngle(cameraFollow, 0.2f * f);
        Float distance2 = CCameraFollow_GetDistance(cameraFollow);
        if (distance2 < 0.8f * asFloat(*camera_near_dist))
            CCameraFollow_AddHeight(cameraFollow, 1.0f);
    }

    // CDebugFont::Draw(): it calls CTextureManager::GetTexture, openGiftag, sceVif1PkAddGsAD, MGGetFBuffTex,
    // closeGiftag, set2DSprite.
    DC_FUNCTION(0x13df40, "Draw__10CDebugFontFv", void, CDebugFont_Draw, (Pointer<CDebugFont> self))
    {
        Frame<0x140> frame;
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x130);
        uint32_t x = self->x;
        uint32_t y = self->y;
        int boxW = self->boxW;
        int boxH = self->boxH;
        Pointer<uint8_t> bytes = AddressOf(self, gap01C[0]);
        portSite(0x13dfa8, {{21, self}, {2, CTextureManager_GetTexture2(TexManager, 0x299068 /* "ankfnt24" */, -1)}});
        portSite(0x13dff0, {{2, CTextureManager_GetTexture2(TexManager, self->texName, -1)}, {22, boxW}, {16, boxH}});
        MGGetFBuffTex(gsTex0Reg);
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            int n = int8_t(*bytes);
            if (!n)
                break;
            loopTurned();
            if (n == 32)
            {
                i += 8;
                bytes++;
            }
            else if (n == 10)
            {
                i2 += 16;
                i = 0;
                bytes++;
            }
            else
            {
                portSite(0x13e314, {{17, bytes}, {18, i}, {19, i2}});
                i += 8;
                bytes++;
            }
        }
        portSite(0x13e420);
        set2DSprite3(0, CTextureManager_GetTexture2(TexManager, self->texName, -1), Rect(x, y, boxW - 1, boxH - 1), Rect(0, 0, boxW, boxH), 64);
    }

    // CreateCollisionMDT(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc64, memcpy,
    // CDataAlloc2_1_::Alloc, __nw, CCollision::CreateBBox, memset, VectorMaxMin, PlaneNormal.
    DC_FUNCTION(0x127250, "CreateCollisionMDT__FPUiP14CDataAlloc2<1>", Pointer<CCollisionMDT>, CreateCollisionMDT, (Pointer<int> mdtHeader, Pointer<CDataAlloc2> dataAlloc2))
    {
        Pointer<MdtHeader> n1_Alloc = CDataAlloc2_1_Alloc64(dataAlloc2, (uint32_t(mdtHeader[2]) >> 4) + 1);
        memcpy(n1_Alloc, mdtHeader, mdtHeader[2]);
        Pointer<CCollisionMDT> operator_new2(operator_new(64, CDataAlloc2_1_Alloc(dataAlloc2, 4)));
        if (operator_new2)
        {
            operator_new2.as<CCollision>()->vtable = CCollisionVtable.as<int>();
            operator_new2.as<CCollision>()->vtable = CCollisionMDTVtable.as<int>();
            operator_new2->mdtData = nullptr;
            operator_new2->polyList = nullptr;
            operator_new2->polyCount = 0;
        }
        operator_new2->mdtData = n1_Alloc;
        CCollision_CreateBBox(operator_new2);
        int vertexOffset = n1_Alloc->vertexOffset;
        uint32_t recordTableOffset = n1_Alloc.address + n1_Alloc->recordTableOffset;
        int polygonOffset = n1_Alloc->polygonOffset;
        Pointer<int> words(n1_Alloc.address + polygonOffset + 24);
        int n = *Pointer<uint32_t>(n1_Alloc.address + polygonOffset + 20);
        int n1_Alloc2 = CDataAlloc2_1_Alloc(dataAlloc2, uint32_t(n * 112) >> 4);
        int i = 0;
        for (;;)
        {
            int polyCount = *Pointer<uint32_t>(n1_Alloc.address + polygonOffset + 20);
            if (uint32_t(i) >= uint32_t(polyCount))
            {
                operator_new2->polyList = Pointer<Float>(n1_Alloc2);
                operator_new2->polyCount = polyCount;
                return operator_new2;
            }
            loopTurned();
            *Pointer<Quad>(n1_Alloc2 + i * 112) = *Pointer<Quad>(n1_Alloc.address + vertexOffset + (*words << 4));
            int n2 = n1_Alloc2 + i * 112 + 16;
            *Pointer<Quad>(n1_Alloc2 + i * 112 + 16) = *Pointer<Quad>(n1_Alloc.address + vertexOffset + (words[1] << 4));
            int n3 = n1_Alloc2 + i * 112 + 32;
            *Pointer<Quad>(n1_Alloc2 + i * 112 + 32) = *Pointer<Quad>(n1_Alloc.address + vertexOffset + (words[2] << 4));
            int n4 = words[3];
            if (n1_Alloc->recordTableOffset && n4 >= 0)
                *Pointer<Quad>(n1_Alloc2 + i * 112 + 64) = *Pointer<Quad>(recordTableOffset + n4 * 16);
            else
                memset(n1_Alloc2 + i * 112 + 64, 0, 16);
            words += 5;
            VectorMaxMin2(n1_Alloc2 + i * 112 + 80, n1_Alloc2 + i * 112 + 96, n1_Alloc2 + i * 112, n2, n3);
            PlaneNormal(n1_Alloc2 + i * 112 + 48, n1_Alloc2 + i * 112, n2, n3);
            i++;
        }
    }

    // CreateBBox(CBox3<f> *, float (*)[4], int): a leaf (no calls).
    DC_FUNCTION(0x1274e0, "CreateBBox__FP8CBox3<f>PA4_fi", void, CreateBBox, (Pointer<Box3> box3, Pointer<FMatrix> matrix, int vertexCount))
    {
        if (!matrix)
        {
            box3->minX = 0.0f;
            box3->maxX = 0.0f;
            box3->minY = 0.0f;
            box3->maxY = 0.0f;
            box3->minZ = 0.0f;
            box3->maxZ = 0.0f;
            return;
        }
        box3->maxX = matrix.as<FVector>()->x;
        box3->maxY = matrix.as<FVector>()->y;
        box3->maxZ = matrix.as<FVector>()->z;
        box3->minX = matrix.as<FVector>()->x;
        box3->minY = matrix.as<FVector>()->y;
        box3->minZ = matrix.as<FVector>()->z;
        for (int i = 0; turn(i < vertexCount); i++)
        {
            Float x = matrix.as<FVector>()->x;
            if (box3->maxX < x)
                box3->maxX = x;
            Float y = matrix.as<FVector>()->y;
            if (box3->maxY < y)
                box3->maxY = y;
            Float z = matrix.as<FVector>()->z;
            if (box3->maxZ < z)
                box3->maxZ = z;
            Float x2 = matrix.as<FVector>()->x;
            if (box3->minX > x2)
                box3->minX = x2;
            Float y2 = matrix.as<FVector>()->y;
            if (box3->minY > y2)
                box3->minY = y2;
            Float z2 = matrix.as<FVector>()->z;
            if (box3->minZ > z2)
                box3->minZ = z2;
            matrix = AddressOf(matrix, m10).as<FMatrix>();
        }
    }

    // CopyFrameVu1(CFrameVu1 *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nw, CFrameVu1::CFrameVu1,
    // CFrameVu1::__as, CopyFrameVu1, CFrame::SetParent.
    DC_FUNCTION(0x127610, "CopyFrameVu1__FP9CFrameVu1P14CDataAlloc2<1>", Pointer<CFrame>, CopyFrameVu1, (Pointer<CFrameVu1> frame2, Pointer<CDataAlloc2> dataAlloc))
    {
        Pointer<CFrame> frame3;
        if (!frame2)
            frame3 = nullptr;
        else
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(dataAlloc, 39);
            Pointer<CFrame> operator_new2(operator_new(624, n1_Alloc));
            if (operator_new2)
                operator_new2 = CFrameVu1_construct(operator_new2).as<CFrame>();
            operator_new2->vtable->initialize(operator_new2);
            CFrameVu1_assign(operator_new2, frame2);
            for (Pointer<CFrame> child = frame2->frame.child; turn(child); child = child->brother)
                CFrame_SetParent(CopyFrameVu1(child, dataAlloc), operator_new2);
            frame3 = operator_new2;
        }
        return frame3;
    }

    // CopyFrame(CFrame *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nw, CFrame::CFrame, CFrame::__as,
    // CopyFrame, CFrame::SetParent.
    DC_FUNCTION(0x127700, "CopyFrame__FP6CFrameP14CDataAlloc2<1>", Pointer<CFrame>, CopyFrame, (Pointer<CFrame> frame2, Pointer<CDataAlloc2> dataAlloc))
    {
        Pointer<CFrame> frame3;
        if (!frame2)
            frame3 = nullptr;
        else
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(dataAlloc, 38);
            Pointer<CFrame> operator_new2(operator_new(608, n1_Alloc));
            if (operator_new2)
                operator_new2 = CFrame_construct(operator_new2).as<CFrame>();
            operator_new2->vtable->initialize(operator_new2);
            CFrame_assign(operator_new2, frame2);
            for (Pointer<CFrame> child = frame2->child; turn(child); child = child->brother)
                CFrame_SetParent(CopyFrame(child, dataAlloc), operator_new2);
            frame3 = operator_new2;
        }
        return frame3;
    }

    // CDataAlloc2<1>::Alloc64(int): it calls CDataAlloc2_1_::Align64, printf.
    DC_FUNCTION(0x127900, "Alloc64__14CDataAlloc2<1>Fi", Pointer<MdtHeader>, CDataAlloc2_1_Alloc64, (Pointer<CDataAlloc2> self, int a1))
    {
        CDataAlloc2_1_Align64(self);
        int used = self->used;
        int base = self->base + (used << 4);
        self->used = used + a1;
        int used2 = self->used;
        int size = self->size;
        if (used2 < size)
            return Pointer<MdtHeader>(base);
        printf(0x298dd0 /* "Alocation Error! %d/%d\n" */, used2, size);
        do
        {
        } while (turn(true));
    }

    // CDataAlloc2<1>::Align64(): it calls printf.
    DC_FUNCTION(0x127980, "Align64__14CDataAlloc2<1>Fv", void, CDataAlloc2_1_Align64, (Pointer<CDataAlloc2> self))
    {
        int used = self->used;
        int base = (self->base + (used << 4)) & 63;
        if (base)
            self->used = used + ((64 - base) >> 4);
        int used2 = self->used;
        int size = self->size;
        if (used2 < size)
            return;
        printf(0x298dd0 /* "Alocation Error! %d/%d\n" */, used2, size);
        do
        {
        } while (turn(true));
    }

    // CDataAlloc<1,1690000>::Alloc64(int): it calls CDataAlloc_1_1690000_::Align64, printf.
    DC_FUNCTION(0x127a00, "Alloc64__21CDataAlloc<1,1690000>Fi", int, CDataAlloc_1_1690000_Alloc64, (Pointer<CDataAlloc1690000> self, int size))
    {
        CDataAlloc_1_1690000_Align64(self);
        int used = self->used;
        int n = self.address + (used << 4);
        self->used = used + size;
        int used2 = self->used;
        if (used2 < 1690000)
            return n;
        printf(0x298dd0 /* "Alocation Error! %d/%d\n" */, used2, 1690000);
        do
        {
        } while (turn(true));
    }

    // CCloth::Initialize(CDataAlloc2<1> *): it calls CDataAlloc2_1_::Align64, CCloth::CreateVUData,
    // CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Alloc64, sceVu0CopyVector, sceVu0AddVector, sceVu0SubVector, vuabs.
    DC_FUNCTION(0x13cbf0, "Initialize__6CClothFP14CDataAlloc2<1>", void, CCloth_Initialize, (Pointer<CCloth> self, int a1))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        Pointer<FVector> delta(frame + 0xa0);
        Pointer<CDataAlloc2> dataAlloc2(a1);
        if (!dataAlloc2)
            dataAlloc2 = VisualData;
        CDataAlloc2_1_Align64(dataAlloc2);
        self->word24 = dataAlloc2->base + (dataAlloc2->used << 4);
        self->vuDataQwords = CCloth_CreateVUData(self, self->word24);
        CDataAlloc2_1_Alloc(dataAlloc2, self->vuDataQwords);
        self->word28 = CDataAlloc2_1_Alloc64(dataAlloc2, self->vuDataQwords).address;
        self->vuDataQwords = CCloth_CreateVUData(self, self->word28);
        for (int point2 = 0; turn(point2 < self->rows); point2++)
        {
            *AddressOf(self, gap6110[point2 * 4 + 4096]).as<uint32_t>() = 0;
            for (int columns = 0; turn(columns < self->columns); columns++)
            {
                copyBytes(vector, 0x251540, 16);
                int n = self.address + columns * 256 + point2 * 16;
                sceVu0CopyVector(n + 8464, vector);
                sceVu0CopyVector(n + 16656, vector);
                sceVu0CopyVector(n + 20752, vector);
                sceVu0CopyVector(n + 12560, vector);
                self->pos[columns].points[point2].w = 1.0f;
                self->prev[columns].points[point2].w = 1.0f;
            }
        }
        for (int columns = 0; turn(columns < self->columns); columns++)
        {
            for (int rows = 0; turn(rows < self->rows); rows++)
            {
                int n = self.address + (rows << 8) + (columns << 4);
                int n2 = n + 4368;
                sceVu0CopyVector(n + 8464, n2);
                sceVu0CopyVector(n + 272, n2);
            }
        }
        copyBytes(vector2, 0x251550, 16);
        int i = 0;
        int rows;
        for (;;)
        {
            rows = self->rows;
            if (i >= rows)
                break;
            loopTurned();
            sceVu0AddVector(vector2, vector2, AddressOf(self, rest[0].points[i]));
            i++;
        }
        self->anchorLocalX = vector2->x / Float(rows);
        self->anchorLocalY = vector2->y / Float(self->rows);
        self->anchorLocalZ = vector2->z / Float(self->rows);
        self->anchorLocalW = 1.0f;
        for (int point2 = 0; turn(point2 < self->columns); point2++)
        {
            int link = 0;
            for (;;)
            {
                int rows2 = self->rows;
                if (link >= rows2)
                    break;
                loopTurned();
                int n = link + 1;
                int n2 = link - 1;
                int n3 = point2 - 1;
                int columns = point2 + 1;
                if (n2 > 0)
                {
                    int n4 = point2 << 4;
                    sceVu0SubVector(delta, self.address + (link << 8) + n4 + 4368, self.address + (n2 << 8) + n4 + 4368);
                }
                else if (n >= rows2)
                {
                    int n4 = point2 << 4;
                    sceVu0SubVector(delta, self.address + (link << 8) + n4 + 4368, self.address + (n2 << 8) + n4 + 4368);
                }
                else
                {
                    int n4 = point2 << 4;
                    sceVu0SubVector(delta, self.address + (link << 8) + n4 + 4368, self.address + (n << 8) + n4 + 4368);
                }
                self->links[link].points[point2].x = vuabs(delta);
                if (columns >= self->columns)
                    sceVu0SubVector(delta, AddressOf(self, pos[link].points[point2]), AddressOf(self, pos[link].points[n3]));
                else
                    sceVu0SubVector(delta, AddressOf(self, pos[link].points[point2]), AddressOf(self, pos[link].points[columns]));
                self->links[link].points[point2].y = vuabs(delta);
                link++;
            }
        }
    }

    // CCloth::Initialize(MDT_HEADER *, CDataAlloc2<1> *): it calls sceVu0CopyVector, memcpy.
    DC_FUNCTION(0x13d050, "Initialize__6CClothFP10MDT_HEADERP14CDataAlloc2<1>", void, CCloth_Initialize2, (Pointer<CCloth> self, Pointer<MdtHeader> mdtHeader, int a2))
    {
        uint32_t n = a2;
        if (!mdtHeader)
            return;
        uint32_t vertexOffset = mdtHeader.address + mdtHeader->vertexOffset;
        uint32_t vectorTableOffset = mdtHeader.address + mdtHeader->vectorTableOffset;
        uint32_t recordTableOffset = mdtHeader.address + mdtHeader->recordTableOffset;
        int polygonOffset = mdtHeader->polygonOffset;
        uint32_t n2 = mdtHeader.address + polygonOffset + 16;
        uint32_t n3 = *Pointer<uint32_t>(mdtHeader.address + polygonOffset + 8);
        uint32_t n4 = 0;
        int rows = 0;
        for (;;)
        {
            if (rows >= self->rows)
            {
                self->vtable->initializeAlloc(self, n);
                return;
            }
            loopTurned();
            int i = 0;
            for (;;)
            {
                int columns = self->columns;
                if (i >= columns)
                    break;
                loopTurned();
                uint32_t n5 = i + rows * columns;
                int n6 = self.address + (rows << 8) + (i << 4);
                sceVu0CopyVector(n6 + 4368, vertexOffset + (n5 << 4));
                Pointer<int> words(n2);
                for (int i2 = 0; turn(i2 < int(n3)); i2++)
                {
                    int n7 = words[1];
                    int n8 = words[2];
                    memcpy(AddressOf(self, gap05C[4]), recordTableOffset + n8 * 96, 96);
                    int n9 = int((words + 3).address);
                    Pointer<int> words2(n9);
                    for (int i3 = 0; turn(i3 < n7); i3++)
                    {
                        if (*words2 == n5)
                        {
                            n4++;
                            sceVu0CopyVector(n6 + 24848, vectorTableOffset + (words2[2] << 4));
                        }
                        words2 += 3;
                    }
                    words = Pointer<int>(n9 + n7 * 12);
                }
                i++;
            }
            rows++;
        }
    }

    // CDataAlloc<1,6000>::Alloc(int): it calls printf.
    DC_FUNCTION(0x143720, "Alloc__18CDataAlloc<1,6000>Fi", void, CDataAlloc_1_6000_Alloc, (Pointer<CDataAlloc6000> self, int a1))
    {
        int used = self->used;
        int used2 = used + a1;
        if (used2 < 6001)
        {
            self->used = used2;
            return;
        }
        printf(0x2996b0 /* "Alocation Error! %d/%d\n" */, used, 6000);
        do
        {
        } while (turn(true));
    }

    // CDataAlloc<1,6000>::Align64(): it calls printf.
    DC_FUNCTION(0x143790, "Align64__18CDataAlloc<1,6000>Fv", void, CDataAlloc_1_6000_Align64, (Pointer<CDataAlloc6000> self))
    {
        int used = self->used;
        int n = (self.address + (used << 4)) & 63;
        if (n)
            self->used = used + (uint32_t(64 - n) >> 4);
        int used2 = self->used;
        if (used2 < 6000)
            return;
        printf(0x2996b0 /* "Alocation Error! %d/%d\n" */, used2, 6000);
        do
        {
        } while (turn(true));
    }

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it calls
    // set3DSprite.
    DC_FUNCTION(0x15d470, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", void, set3DSprite2, (int a0, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<int> intVector, Pointer<int> intVector2, Pointer<int> intVector3, Pointer<int> intVector4, int alpha))
    {
        Frame<0x20> frame;
        Pointer<SpriteRgba> spriteRgba(frame + 0x1c);
        *spriteRgba = *Pointer<SpriteRgba>(0x2a1eec);
        spriteRgba->alpha = alpha;
        set3DSprite3(a0, texture, intRect, intVector, intVector2, intVector3, intVector4, spriteRgba);
    }

    // CWind::CWind(): it calls rand.
    DC_FUNCTION(0x13b5e0, "__ct__5CWindFv", void, CWind_construct, (Pointer<CWind> self))
    {
        self->velocity = 0.0f;
        self->gust = Float(rand()) / 2.1474836e+09f;
    }

    // CCloth::CCloth(int, int, float): it calls CVisualVu1::CVisualVu1, CCloth::InitParam.
    DC_FUNCTION(0x13cb70, "__ct__6CClothFiif", Pointer<CCloth>, CCloth_construct, (Pointer<CCloth> self, int rows, int columns, Float a3))
    {
        CVisualVu1_construct(self);
        self->vtable = CClothVtable;
        CCloth_InitParam(self);
        self->rows = rows;
        self->columns = columns;
        self->word34 = a3;
        return self;
    }

    // CBound::CBound(float, float, float): it calls CBound::InitParam, CBound::SetDir.
    DC_FUNCTION(0x13dd70, "__ct__6CBoundFfff", Pointer<CBound>, CBound_construct, (Pointer<CBound> self, Float sizeX, Float sizeY, Float sizeZ))
    {
        Frame<0x40> frame;
        Pointer<FVector> dir(frame + 0x30);
        self->vtable = CBoundVtable.address;
        CBound_InitParam(self);
        self->sizeX = sizeX;
        self->sizeY = sizeY;
        self->sizeZ = sizeZ;
        if (self->sizeX > 0.0f)
            self->invSizeX = 1.0f / sizeX;
        if (self->sizeY > 0.0f)
            self->invSizeY = 1.0f / sizeY;
        if (self->sizeZ > 0.0f)
            self->invSizeZ = 1.0f / sizeZ;
        copyBytes(dir, 0x251570, 16);
        CBound_SetDir(self, dir);
        return self;
    }

    // CObject::CObject(): it calls CObject::CObject.
    DC_FUNCTION(0x143650, "__ct__7CObjectFv", void, CObject_construct, (Pointer<CObject> self))
    {
        CObject_construct2(self, 1.0f);
    }

    // CSHOT_EFFECT::CSHOT_EFFECT(): it calls CCharacter::CCharacter, __construct_array.
    DC_FUNCTION(0x143680, "__ct__12CSHOT_EFFECTFv", Pointer<CShotEffect>, CSHOT_EFFECT_construct, (Pointer<CShotEffect> self))
    {
        CCharacter_construct(AddressOf(self, chara));
        game_construct_array(AddressOf(self, charas[0]), 0x143530, 0, 4528, 8);
        return self;
    }

    // CHitMark::CHitMark(): it calls CObject::CObject.
    DC_FUNCTION(0x1436e0, "__ct__8CHitMarkFv", Pointer<CHitMark>, CHitMark_construct, (Pointer<CHitMark> self))
    {
        CObject_construct(self);
        self->vtable = CHitMarkVtable.as<int>();
        return self;
    }

    // CDataAlloc2<1>::CDataAlloc2<1>(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x143820, "__ct__14CDataAlloc2<1>Fv", Pointer<CDataAlloc2>, CDataAlloc2_1_construct, (Pointer<CDataAlloc2> self))
    {
        return CDataAlloc2_1_construct2(self, -1);
    }

    // CDataAlloc<1,6000>::CDataAlloc<1,6000>(): a leaf (no calls).
    DC_FUNCTION(0x143850, "__ct__18CDataAlloc<1,6000>Fv", void, CDataAlloc_1_6000_construct, (Pointer<CDataAlloc6000> self))
    {
        self->used = 0;
    }

    // CScriptInterpreter::CScriptInterpreter(): a leaf (no calls).
    DC_FUNCTION(0x15f2b0, "__ct__18CScriptInterpreterFv", void, CScriptInterpreter_construct, (Pointer<CScriptInterpreter> self))
    {
        self->scriptSize = 0;
        self->readPos = 0;
        self->script = nullptr;
        self->script = nullptr;
        self->scriptSize = 0;
        self->readPos = 0;
        self->bufferUsed = 0;
        self->command = -1;
        self->tags = nullptr;
        self->functions = nullptr;
    }

    // CCloth::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_FUNCTION(0x13c470, "DrawVu1__6CClothFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CCloth_DrawVu1, (Pointer<CCloth> self, Pointer<int> current, Pointer<FMatrix> matrix, int mgRenderInfo2, int a4, int a5, int a6, int a7))
    {
        CCloth_CreateVUData(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36));
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36);
        return CVisualVu1_DrawVu12(self, current, matrix, mgRenderInfo2, a4, a5, a7, 0);
    }
    DC_REPLACED(0x13c470);

    // CCloth::CreateVUData(unsigned int *): it calls SetMaterial, CTextureManager::GetTexture, SetTEX0.
    DC_FUNCTION(0x13c5f0, "CreateVUData__6CClothFPUi", int, CCloth_CreateVUData, (Pointer<CCloth> self, Pointer<int> out))
    {
        Frame<0x100> frame;
        Pointer<Quad> values(frame + 0x50);
        Pointer<Float> material(frame + 0xa0);
        copyBytes(values, 0x2514e0, 80);
        material[4] = 0.3f;
        material[5] = 0.3f;
        material[6] = 0.3f;
        material[7] = 0.0f;
        *material.as<Quad>() = values[4];
        *Pointer<Quad>(frame + 0xc0) = values[4];
        int flag = 0;
        int setMaterial = SetMaterial(out, material);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, AddressOf(self, byte94), -1);
        int n;
        if (texture)
            n = setMaterial + SetTEX0(out + setMaterial, texture->tex0, texture->tex1);
        else
            n = setMaterial + SetTEX0(out + setMaterial, 0, 0);
        for (int i = 0; turn(i < self->rows - 1); i++)
        {
            int columns = self->columns;
            *(out + n).as<Quad>() = values[3];
            out[n + 4] = (columns * 2) | 32768;
            out[n + 4 + 1] = 0x302e4000;
            out[n + 4 + 2] = 1042;
            out[n + 4 + 3] = 0;
            out[n + 8] = columns * 2;
            out[n + 8 + 1] = 4;
            out[n + 8 + 2] = 0;
            out[n + 8 + 3] = 0;
            int i2 = int((out + (n + 12)).address);
            int n2 = columns << 5;
            int i3 = i2 + n2;
            int i4 = i3 + n2;
            if (*AddressOf(self, gap6110[i * 4 + 4096]).as<uint32_t>())
            {
                for (int i5 = 0; turn(i5 < (columns * 2) >> 1); i5++)
                {
                    *Pointer<Quad>(i2) = *AddressOf(self, pos[i + 1].points[i5]).as<Quad>();
                    *Pointer<Quad>(i3) = *AddressOf(self, normals[i + 1].points[i5]).as<Quad>();
                    *Pointer<Quad>(i4) = *AddressOf(self, gap6110[(i + 1) * 256 + i5 * 16]).as<Quad>();
                    *Pointer<Quad>(i2 + 16) = *AddressOf(self, pos[i].points[i5]).as<Quad>();
                    i2 += 32;
                    *Pointer<Quad>(i3 + 16) = *AddressOf(self, normals[i].points[i5]).as<Quad>();
                    i3 += 32;
                    *Pointer<Quad>(i4 + 16) = *AddressOf(self, gap6110[i * 256 + i5 * 16]).as<Quad>();
                    i4 += 32;
                }
            }
            else
            {
                for (int i5 = 0; turn(i5 < (columns * 2) >> 1); i5++)
                {
                    *Pointer<Quad>(i2) = *AddressOf(self, pos[i].points[i5]).as<Quad>();
                    *Pointer<Quad>(i3) = *AddressOf(self, normals[i].points[i5]).as<Quad>();
                    *Pointer<Quad>(i4) = *AddressOf(self, gap6110[i * 256 + i5 * 16]).as<Quad>();
                    *Pointer<Quad>(i2 + 16) = *AddressOf(self, pos[i + 1].points[i5]).as<Quad>();
                    i2 += 32;
                    *Pointer<Quad>(i3 + 16) = *AddressOf(self, normals[i + 1].points[i5]).as<Quad>();
                    i3 += 32;
                    *Pointer<Quad>(i4 + 16) = *AddressOf(self, gap6110[(i + 1) * 256 + i5 * 16]).as<Quad>();
                    i4 += 32;
                }
            }
            out[n + 3] |= (columns * 6 + 2) << 16;
            if (!flag)
            {
                *Pointer<Quad>(int((out + (n + 12 + columns * 24)).address)) = values[1];
                flag = 1;
            }
            else
                *Pointer<Quad>(int((out + (n + 12 + columns * 24)).address)) = values[2];
            n = n + 12 + columns * 24 + 4;
        }
        *(out + n).as<Quad>() = values[0];
        int n2 = n + 4;
        int n3 = n2 & 3;
        if (n2 >= 0)
            return ((n + 4) >> 2) + (n3 != 0);
        if (n3)
            return ((n + 4) >> 2) + (n3 - 4 != 0);
        return ((n + 4) >> 2) + (n3 != 0);
    }
    DC_REPLACED(0x13c5f0);

    // openGiftag(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag.
    DC_FUNCTION(0x13dea0, "openGiftag__FP13sceVif1Packet", void, openGiftag, (int vif1Packet))
    {
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
    }
    DC_REPLACED(0x13dea0);

    // closeGiftag(sceVif1Packet *): it calls sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x13df00, "closeGiftag__FP13sceVif1Packet", void, closeGiftag, (int vif1Packet))
    {
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x13df00);
}
