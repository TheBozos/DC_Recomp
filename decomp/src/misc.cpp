// Small routines of their own: CBound's direction, the editor's key lock check, the
// texture filter switch, CheckChar.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include "vector.h"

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
    DC_FUNCTION(0x13d840, "SetDir__6CBoundFPfPf", void, CBound_SetDir2, (int self, int eye, int at2))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x251560);
        sceVu0CameraMatrix(self + 128, frame + 0x20, eye, at2);
        sceVu0TransposeMatrix(self + 64, self + 128);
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
        int n = 0;
        int64_t n2 = int64_t(int8_t(c));
        if (n2 == 32)
            n = 1;
        if (n2 == 9)
            n = 1;
        if (n2 == 10)
            n = 1;
        if (n2 == 13)
            return 0;
        return !n;
    }

    // void CWind::GetWindNoise(float *out): the wind's direction (+ 0x10) scaled by its strength (+ 0x00) times its
    // noise (+ 0x20) (sceVu0ScaleVector, guest code). v0 this, f0/f1 the factors.
    DC_FUNCTION(0x13b4f0, "GetWindNoise__5CWindFPf", void, CWind_GetWindNoise, (int self, int out))
    {
        sceVu0ScaleVector(out, self + 16, asFloat(*Pointer<uint32_t>(self + 32)) * asFloat(*Pointer<uint32_t>(self)));
    }

    // void CMapParts::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_FUNCTION(0x19a7b0, "GetPosition__9CMapPartsFPf", void, CMapParts_GetPosition, (int self, int out))
    {
        sceVu0CopyVector(out, self + 16);
    }

    // void *CDataAlloc2<1>::Alloc(int n): n 16-byte units from the pool (+ 0x00 its base, + 0x08 used, + 0x0C its
    // size). Past its size the game prints the overflow (guest code) and hangs there, a loop with a checkpoint.
    DC_FUNCTION(0x1278a0, "Alloc__14CDataAlloc2<1>Fi", int, CDataAlloc2_1_Alloc, (int self, int a1))
    {
        int n = *Pointer<uint32_t>(self + 8);
        int n2 = n + a1;
        int n3 = *Pointer<uint32_t>(self + 12);
        if (n3 >= n2)
        {
            int n4 = *Pointer<uint32_t>(self) + (n << 4);
            *Pointer<uint32_t>(self + 8) = n2;
            return n4;
        }
        printf(int(0x298dd0 /* "Alocation Error! %d/%d\n" */), n, n3);
        do
        {
        } while (turn(true));
    }

    // ITEM_INFO *GetCommonItemInfo(int item): the common items' table (0x27DE50, 8 bytes each); items 1-80 at
    // 175 on, the others 81 back. 0 (v0 cleared whole) for item <= 0. at and a0 as the original leaves them.
    DC_FUNCTION(0x1d0dd0, "GetCommonItemInfo__Fi", int, GetCommonItemInfo, (int item))
    {
        if (item <= 0)
            return 0;
        return (ComItemInfo + (item < 81 ? item + 175 : item - 81) * 8).address;
    }

    DC_FUNCTION(0x13dc70, "UpDate__6CBoundFv", void, CBound_UpDate, (Pointer<CBound> self))
    {
        uint32_t attached = self->attached.address;
        if (attached == 2)
            CBound_UpDateDirPos(self);
        else if (attached == 1)
            CBound_UpDateDir(self);
        int word00 = self->word00;
        if (!word00)
            return;
        CBound_UpDate(word00);
    }

    // int CNPCharacter::CheckSeq(): whether its sequence changed (+ 0x11B4 against + 0x11B8). v1 the first.
    DC_FUNCTION(0x156450, "CheckSeq__12CNPCharacterFv", int, CNPCharacter_CheckSeq, (int self))
    {
        return (*Pointer<uint32_t>(self + 4532) ^ *Pointer<uint32_t>(self + 4536)) != 0;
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
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        return *Pointer<uint32_t>(dngStatus + 17180);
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
    DC_FUNCTION(0x1be890, "CheckLife__11CUserStatusFv", int, CUserStatus_CheckLife, (int self))
    {
        int n = *Pointer<int8_t>(self + 4) << 1;
        if (*Pointer<int16_t>(n + self + 35432) && *Pointer<int16_t>(n + self + 35420) <= 0)
            return 0;
        if (*Pointer<int16_t>(n + self + 18) > 0)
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
        int n = 0;
        int n2 = int8_t(c & 255);
        if (n2 == 32)
            n = 1;
        if (n2 == 9)
            n = 1;
        if (n2 == 10)
            n = 1;
        if (n2 == 13)
            return 0;
        return !n;
    }

    // MENU_ICON_INFO *GetMenuIconInfo(int i): the icon's entry (0x28 bytes) in its language's table (0x2945A0, 0x230
    // per language). s0 i; v1 the language's table.
    DC_FUNCTION(0x22df40, "GetMenuIconInfo__Fi", int, GetMenuIconInfo, (int i))
    {
        return (MenuIcon + (i * 40 + GetMenuLangFlag() * 560)).address;
    }

    // CFrame *CMapObject::GetCollisionFrame(): its collision frame (+ 0xD0), when it has collision (+ 0xC4), placed
    // as the object: its matrix (+ 0x10, 0x127EE0), position (+ 0x60, CFrame::SetPosition 0x128DC0... as called),
    // rotation (+ 0x90, 0x127F50). nullptr: v0 cleared whole. s0 this.
    DC_FUNCTION(0x1574f0, "GetCollisionFrame__10CMapObjectFv", int, CMapObject_GetCollisionFrame, (Pointer<CMapObject> self))
    {
        if (!self->shown)
            return 0;
        int n = self->collisionFrame;
        if (!n)
            return 0;
        CFrame_SetPosition(n, AddressOf(self, position));
        CFrame_SetRotation(self->collisionFrame, self->rotation.x, self->rotation.y, self->rotation.z);
        CFrame_SetScale2(self->collisionFrame, self->scale.x, self->scale.y, self->scale.z);
        return self->collisionFrame;
    }

    // int FrameOnOff(CFrame *root, char *name, int on): the named frame's (SearchFrame) on/off half-word (+ 0xB0).
    // v0 cleared whole either way. s0 on.
    DC_FUNCTION(0x17dd40, "FrameOnOff__FP6CFramePci", int, FrameOnOff, (int root, int name2, int on))
    {
        if (!root)
            return 0;
        if (!name2)
            return 0;
        int frame2 = CFrame_SearchFrame(root, name2);
        if (!frame2)
            return 0;
        *Pointer<uint16_t>(frame2 + 176) = on;
        return 0;
    }

    // SE_INFO *GetSeInfo(int se): a sound effect's entry (6 bytes each). 0-99 and 500-2799 from the common table
    // (0x25DFB0); 100-299 from the loaded bank's (sndSeBankTable indexes the bank list at gp - 0x7918, 100 the
    // first); 300-399 and 400-499 from the map's and the voice set's tables (sndSeMapTable into 0x265BA0, sndVoiceNo
    // into 0x266580),
    // when one is loaded; else from the common table. Out of range: v0 cleared whole. Registers as the original's.
    DC_FUNCTION(0x15a0b0, "GetSeInfo__Fi", int, GetSeInfo, (int se2))
    {
        World &w = world();
        uint32_t n = se2;
        if (se2 < 0)
            return 0;
        if (se2 >= 2800)
            return 0;
        int sndSeBankTable = w.sndSeBankTable;
        if (sndSeBankTable >= 0 && se2 >= 100 && se2 < 300)
            return basic_se_info[sndSeBankTable] + (n - 100) * 6;
        if (se2 >= 300 && se2 < 400)
        {
            int sndSeMapTable = w.sndSeMapTable;
            if (sndSeMapTable >= 0)
            {
                int n2 = cap_se_info[sndSeMapTable];
                if (n2)
                    return n2 + (n - 300) * 3 * 2;
            }
        }
        if (se2 >= 400 && se2 < 500)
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
    DC_FUNCTION(0x22dd90, "RetCTex__FsRiRi", int, RetCTex, (int item, int u, int v))
    {
        World &w = world();
        int commonItemInfo = GetCommonItemInfo(int16_t(item));
        if (!commonItemInfo)
            return 0;
        int n = *Pointer<int16_t>(commonItemInfo + 4);
        if (n < 0)
            return 0;
        int n2 = n + 8;
        int i = n2 & 7;
        if (n2 < 0 && i)
            i -= 8;
        *Pointer<uint32_t>(u) = i << 5;
        *Pointer<uint32_t>(v) = (n >> 3) << 5;
        int n3 = *Pointer<int8_t>(commonItemInfo);
        int itemIconTexture = 0;
        if (n3 != 2 && n3)
        {
            if (n3 == 1)
                itemIconTexture = w.itemIconTexture;
        }
        else
            itemIconTexture = w.weaponIconTexture.address;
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
    DC_FUNCTION(0x22ba50, "GetPathReadDifferntLang__FPc", void, GetPathReadDifferntLang, (int a0))
    {
        strcpy(a0, GetMenuTextureDir());
        strcat(a0, GetNowSelectLanguage(GetMenuLangFlag()));
    }

    // LoadFileBGMenuData(...): it calls GetPathReadDifferntLang, strcat, LoadFileBG.
    DC_FUNCTION(0x22bab0, "LoadFileBGMenuData__FPcP1", int, LoadFileBGMenuData, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<FileSize> fileSize(frame + 0x3c);
        if (!a0 || !a1)
            return -1;
        GetPathReadDifferntLang(MenuGrobalDir);
        strcat(MenuGrobalDir.address, a0);
        LoadFileBG(MenuGrobalDir, a1, fileSize);
        return fileSize->size;
    }

    // MenuTextureDelete(int *): it calls CTextureManager::DeleteTextureBlock, printf.
    DC_FUNCTION(0x22d130, "MenuTextureDelete__FPi", void, MenuTextureDelete, (int a0))
    {
        int i = 0;
        for (;;)
        {
            int n = *Pointer<uint32_t>(a0 + i * 4);
            if (n == -1)
                return;
            loopTurned();
            CTextureManager_DeleteTextureBlock(TexManager, n);
            printf(int(0x29f180 /* "delete block: %d\n" */), int(*Pointer<uint32_t>(a0 + i * 4)));
            i++;
        }
    }

    // AllFillBoxForMenu(unsigned char, unsigned char, unsigned char, unsigned char): it calls MGFillBox.
    DC_FUNCTION(0x22d1b0, "AllFillBoxForMenu__FUcUcUcUc", int, AllFillBoxForMenu, (int a0, int a1, int a2, int a3))
    {
        Frame<0x20> frame;
        Pointer<IntRect> intRect(frame + 0x10);
        int n = a0;
        int n2 = a1;
        int n3 = a2;
        int n4 = a3;
        int n5 = a0 & 255;
        if (n5 < 0 || n5 >= 256)
            n = 128;
        int n6 = n2 & 255;
        if (n6 < 0 || n6 >= 256)
            n2 = 128;
        int n7 = n3 & 255;
        if (n7 < 0 || n7 >= 256)
            n3 = 128;
        int n8 = n4 & 255;
        if (n8 < 0 || n8 >= 256)
            n4 = 128;
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 10240;
        intRect->h = 7168;
        return MGFillBox(intRect, n, n2, n3, n4);
    }

    // AllFadeForMenu(int): it calls AllFillBoxForMenu.
    DC_FUNCTION(0x22d280, "AllFadeForMenu__Fi", int, AllFadeForMenu, (int a0))
    {
        return AllFillBoxForMenu(0, 0, 0, a0 & 255);
    }

    // FrameImageDraw(int, int): it calls CTextureManager::GetTexture, GetVif1Packet, CTextureManager::ReloadTexture,
    // MGSetGsTEXA, set2DSprite.
    DC_FUNCTION(0x22d2b0, "FrameImageDraw__Fii", void, FrameImageDraw, (int a0, int a1))
    {
        Frame<0x50> frame;
        Pointer<GsTexaReg> gsTexaReg(frame + 0x48);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29f198 /* "frame_image" */, -1));
        if (!texture2)
            return;
        int vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(TexManager, vif1Packet, texture2->group);
        *Pointer<uint8_t>(texture2.address + 44) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0x49) = (*Pointer<uint8_t>(frame + 0x49) & -129) | 128;
        *Pointer<uint8_t>(gsTexaReg.address) = 128;
        MGSetGsTEXA(gsTexaReg);
        int vif1Packet2 = GetVif1Packet();
        int n = a0 & 255;
        set2DSprite6(vif1Packet2, texture2, g_MenuDispRc, g_MenuDispRc, n, n, n, a1 & 255);
        MGSetGsTEXA(0);
    }

    // MenuTextureClip(int &, int &, int &, int, int): a leaf (no calls).
    DC_FUNCTION(0x22de80, "MenuTextureClip__FRiRiRiii", void, MenuTextureClip, (int a0, int a1, int a2, int a3, int a4))
    {
        int n = *Pointer<uint32_t>(a0);
        if (n < a3)
        {
            int n2 = n + *Pointer<uint32_t>(a2);
            if (a3 < n2)
            {
                *Pointer<uint32_t>(a2) = n2 - a3;
                *Pointer<uint32_t>(a1) += a3 - *Pointer<uint32_t>(a0);
                *Pointer<uint32_t>(a0) = a3;
            }
        }
        int n2 = *Pointer<uint32_t>(a0);
        if (n2 >= a4)
            return;
        if (a4 >= int(n2 + *Pointer<uint32_t>(a2)))
            return;
        *Pointer<uint32_t>(a2) = a4 - n2;
    }

    // GetWeaponDataInfo(int): a leaf (no calls).
    DC_FUNCTION(0x1d0d90, "GetWeaponDataInfo__Fi", int, GetWeaponDataInfo, (int a0))
    {
        if (a0 < 0)
            return 0;
        return (WeaponList + a0 * 76).address;
    }

    // GetItemTypeInfo(int, char *): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1d0e30, "GetItemTypeInfo__FiPc", int, GetItemTypeInfo, (int a0, int a1))
    {
        if (a0 <= 0)
            return -1;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        *Pointer<uint8_t>(a1) = uint8_t(commonItemInfo->kind);
        return commonItemInfo->index;
    }

    // GetItemData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0e80, "GetItemData__Fi", int, GetItemData, (int a0))
    {
        Frame<0x20> frame;
        int itemTypeInfo = GetItemTypeInfo(a0, frame + 0x1c);
        if (int8_t(*Pointer<uint8_t>(frame + 0x1c)) == 1 && itemTypeInfo >= 0)
            return (ITEM_LIST + itemTypeInfo).address;
        return 0;
    }

    // GetAttachData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0ef0, "GetAttachData__Fi", int, GetAttachData, (int a0))
    {
        Frame<0x20> frame;
        int itemTypeInfo = GetItemTypeInfo(a0, frame + 0x1c);
        if (!*Pointer<uint8_t>(frame + 0x1c) && itemTypeInfo >= 0)
            return (g_AttachList + itemTypeInfo * 32).address;
        return 0;
    }

    // CMapParts::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x19a7e0, "SetPosition__9CMapPartsFPf", void, CMapParts_SetPosition, (int self, int a1))
    {
        sceVu0CopyVector(self + 16, a1);
    }

    // CMapParts::SetPosition(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x19a810, "SetPosition__9CMapPartsFfff", void, CMapParts_SetPosition2, (Pointer<CMapParts> self, Float a1, Float a2, Float a3))
    {
        self->positionX = a1;
        self->positionY = a2;
        self->positionZ = a3;
    }

    // CMapParts::SetRotation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x19a830, "SetRotation__9CMapPartsFfff", void, CMapParts_SetRotation, (Pointer<CMapParts> self, Float a1, Float a2, Float a3))
    {
        self->rotationX = a1;
        self->rotationY = a2;
        self->rotationZ = a3;
    }

    // LoadMDSFile(unsigned int *, int, int): it calls LoadMDSFile.
    DC_FUNCTION(0x1274a0, "LoadMDSFile__FPUiii", int, LoadMDSFile, (int a0, int a1, int a2))
    {
        return LoadMDSFile2(a0, VisualData, a1, 0, 0);
    }

    // LoadLODData(CFrameVu1 **, char **, unsigned int *, int): a leaf (no calls).
    DC_FUNCTION(0x1277f0, "LoadLODData__FPP9CFrameVu1PPcPUii", void, LoadLODData, (int a0, int a1, int a2, int a3))
    {
    }

    // LoadCollisionFile(unsigned int *): it calls LoadCollisionFile.
    DC_FUNCTION(0x127800, "LoadCollisionFile__FPUi", int, LoadCollisionFile, (int a0))
    {
        return LoadCollisionFile2(a0, VisualData);
    }

    // CCollision::GetPolygon(int, float (*)[4], float (*)[4], float (*)[4]): a leaf (no calls).
    DC_FUNCTION(0x127830, "GetPolygon__10CCollisionFiPA4_fPA4_fPA4_f", int, CCollision_GetPolygon, (int self, int a1, int a2, int a3, int a4))
    {
        return 0;
    }

    // CCollision::GetMaxY(float *): a leaf (no calls).
    DC_FUNCTION(0x127840, "GetMaxY__10CCollisionFPf", int, CCollision_GetMaxY, (int self, int a1))
    {
        return 0;
    }

    // CCollision::Intersection(float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x127850, "Intersection__10CCollisionFPfPfPf", int, CCollision_Intersection, (int self, int a1, int a2, int a3))
    {
        return 0;
    }

    // CCollision::PickUpNearPoly(CCPoly *): a leaf (no calls).
    DC_FUNCTION(0x127860, "PickUpNearPoly__10CCollisionFP6CCPoly", int, CCollision_PickUpNearPoly, (int self, int a1))
    {
        return 0;
    }

    // CCollision::PickUpNearPoly(CCPoly *, const CBoxVu0 &): a leaf (no calls).
    DC_FUNCTION(0x127870, "PickUpNearPoly__10CCollisionFP6CCPolyRC7CBoxVu0", int, CCollision_PickUpNearPoly2, (int self, int a1, int a2))
    {
        return 0;
    }

    // CCollision::PickUpNearPoly(CCPoly *, float *, float): a leaf (no calls).
    DC_FUNCTION(0x127880, "PickUpNearPoly__10CCollisionFP6CCPolyPff", int, CCollision_PickUpNearPoly3, (int self, int a1, int a2, Float a3))
    {
        return 0;
    }

    // CCollision::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x127890, "Initialize__10CCollisionFv", void, CCollision_Initialize, (int self))
    {
    }

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x13b020, "SearchCommand__FR9input_strPi", int, SearchCommand, (Pointer<InputText> a0, int a1))
    {
        Frame<0x150> frame;
        if (!SkipSpace(a0))
            return 0;
        int i = 0;
        do
        {
            int pos3 = a0->pos;
            int n = *Pointer<uint8_t>(a0->text + pos3);
            a0->pos = pos3 + 1;
            int n2 = 1;
            if (a0->size < a0->pos)
                n2 = 0;
            if (!n2 && !i)
                return 0;
            if (!CheckChar(int8_t(n)))
                break;
            Pointer<InfoSearchCommandFrame>(i + (frame + 0))->word[0] = n;
            i++;
        } while (turn(true));
        Pointer<InfoSearchCommandFrame>(i + (frame + 0))->word[0] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 19)
            {
                *Pointer<uint32_t>(a1) = 20;
                return 1;
            }
            loopTurned();
            if (!strcmp(Command[i2].name, frame + 0x50))
            {
                *Pointer<uint32_t>(a1) = i2;
                return 1;
            }
            i2++;
        }
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x13b170, "SkipSpace__FR9input_str", int, SkipSpace, (Pointer<InputText> a0))
    {
        int text = a0->text;
        int pos3;
        for (pos3 = a0->pos; turn(pos3 < a0->size); pos3++)
        {
            if (CheckChar(int8_t(*Pointer<uint8_t>(text + pos3))))
                break;
        }
        a0->pos = pos3;
        if (pos3 >= a0->size)
            return 0;
        return 1;
    }

    // PreProcess(input_str &): a leaf (no calls).
    DC_FUNCTION(0x13b270, "PreProcess__FR9input_str", void, PreProcess, (Pointer<InputText> a0))
    {
        int text = a0->text;
        int i = 0;
        while (turn(i < a0->size))
        {
            if (*Pointer<uint8_t>(text + i) == 47 && *Pointer<uint8_t>(text + i + 1) == 47)
            {
                while (turn(i < a0->size))
                {
                    int n = *Pointer<uint8_t>(text + i);
                    if (n == 10 || n == 13)
                        break;
                    *Pointer<uint8_t>(text + i) = 32;
                    i++;
                }
            }
            if (*Pointer<uint8_t>(text + i) == 47 && *Pointer<uint8_t>(text + i + 1) == 42)
            {
                for (;;)
                {
                    if (i >= a0->size)
                        goto L1;
                    loopTurned();
                    if (*Pointer<uint8_t>(text + i) == 42 && *Pointer<uint8_t>(text + i + 1) == 47)
                        break;
                    *Pointer<uint8_t>(text + i) = 32;
                    i++;
                }
                *Pointer<uint8_t>(text + i) = 32;
                *Pointer<uint8_t>(text + i + 1) = 32;
            }
            else
                i++;
        L1:
            ;
        }
    }

    // CWind::SetVelocity(float): a leaf (no calls).
    DC_FUNCTION(0x13b4b0, "SetVelocity__5CWindFf", void, CWind_SetVelocity, (Pointer<CWind> self, Float a1))
    {
        self->velocity = a1;
    }

    // CWind::GetWind(float *): it calls sceVu0ScaleVector.
    DC_FUNCTION(0x13b4c0, "GetWind__5CWindFPf", void, CWind_GetWind, (Pointer<CWind> self, int a1))
    {
        sceVu0ScaleVector(a1, int(AddressOf(self, gap004[12]).address), self->velocity);
    }

    // CWind::Step(): it calls rand.
    DC_FUNCTION(0x13b530, "Step__5CWindFv", void, CWind_Step, (Pointer<CWind> self))
    {
        Float f2 = Float(rand()) / 2.1474836e+09f - 0.5f;
        Float f3 = self->gust + 0.2f * f2;
        self->gust = f3;
        if (f3 < 0.0f)
            self->gust = 0.0f;
        if (self->gust <= 1.0f)
            return;
        self->gust = 1.0f;
    }

    // CCloth::Draw(): it calls CFrameVu1::CFrameVu1, CFrameVu1::SetVisual, CFrameAttr::CFrameAttr, CFrame::SetAttr,
    // CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x13b640, "Draw__6CClothFv", void, CCloth_Draw, (int self))
    {
        Frame<0x300> frame;
        Pointer<ClothDrawFrame> clothDrawFrame(frame + 0x0);
        Pointer<CFrame> frame2(frame + 0x20);
        Pointer<FrameAttributes> frameAttributes(frame + 0x290);
        CFrameVu1_construct(frame2);
        CFrameVu1_SetVisual(frame2, self);
        Float f2 = Float(10000);
        frame2->boxAX = f2;
        frame2->boxAY = f2;
        frame2->boxAZ = f2;
        Float f3 = Float(-10000);
        frame2->boxBX = f3;
        frame2->boxBY = f3;
        frame2->boxBZ = f3;
        for (int i = 0; turn(i < 8); i++)
        {
            clothDrawFrame->corners[0] = frame + 0x40;
            clothDrawFrame->corners[1] = frame + 0x30;
            Pointer<CFrame>(clothDrawFrame.address)->boxCorners[i + 2].w = 1.0f;
            Pointer<CFrame>(clothDrawFrame.address)->boxCorners[i + 2].x = Pointer<FVector>(clothDrawFrame->corners[i & 1])->x;
            Pointer<CFrame>(clothDrawFrame.address)->boxCorners[i + 2].y = Pointer<FVector>(clothDrawFrame->corners[(i & 2) != 0])->y;
            Pointer<CFrame>(clothDrawFrame.address)->boxCorners[i + 2].z = Pointer<FVector>(clothDrawFrame->corners[(i & 4) != 0])->z;
        }
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 0;
        frameAttributes->renderBit = 0;
        frameAttributes->scissor = 0;
        CFrame_SetAttr(frame2, frameAttributes, 1, 0);
        CFrame_SetPosition2(frame2, 0.0f, 0.0f, 0.0f);
        MGDraw(frame2);
    }

    // CCloth::Clear(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x13b7a0, "Clear__6CClothFv", void, CCloth_Clear, (Pointer<CCloth> self))
    {
        Frame<0xa0> frame;
        int anchorFrame = self->anchorFrame.address;
        if (anchorFrame)
            CFrame_GetLWMatrix(anchorFrame, frame + 0x60);
        sceVu0ApplyMatrix(int(AddressOf(self, anchorX).address), frame + 0x60, int(AddressOf(self, anchorLocalX).address));
        for (int i = 0; turn(i < self->columns); i++)
        {
            for (int i2 = 0; turn(i2 < self->rows); i2++)
            {
                int n = int(AddressOf(self, pos[i2].points[i]).address);
                self->vel[i2].points[i].x = 0.0f;
                self->vel[i2].points[i].y = 0.0f;
                self->vel[i2].points[i].z = 0.0f;
                if (self->anchorFrame)
                {
                    sceVu0ApplyMatrix(n, frame + 0x60, int(AddressOf(self, rest[i2].points[i]).address));
                    sceVu0CopyVector(int(AddressOf(self, prev[i2].points[i]).address), n);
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
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0x100);
        Pointer<FVector> vector4(frame + 0x120);
        Pointer<FVector> vector5(frame + 0x130);
        Pointer<FVector> vector6(frame + 0x180);
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        if (a1 < 0)
            CCloth_Clear(self);
        else
        {
            int n = 0;
            Float floorY = self->floorY;
            for (int i = 0; turn(i < self->rows); i++)
            {
                for (int i2 = 0; turn(i2 < self->columns); i2++)
                    *Pointer<Quad>(i * 256 + 0x70000000 + i2 * 16) = *Pointer<Quad>(int(AddressOf(self, pos[i].points[i2]).address));
            }
            int anchorFrame = self->anchorFrame.address;
            if (anchorFrame)
            {
                CFrame_GetLWMatrix(anchorFrame, frame + 0xc0);
                sceVu0ApplyMatrix(vector.address, frame + 0xc0, int(AddressOf(self, anchorLocalX).address));
                sceVu0SubVector(vector2.address, vector.address, int(AddressOf(self, anchorX).address));
                if (vuabs(vector2) <= 10.0f && !self->followFull)
                {
                    vector2->x *= self->followX;
                    vector2->y *= self->followY;
                    vector2->z *= self->followZ;
                }
                else
                    n = 1;
                self->anchorX = vector->x;
                self->anchorY = vector->y;
                self->anchorZ = vector->z;
            }
            loadVector(vf[1], frame + 0xc0);
            loadVector(vf[2], frame + 0xc0 + 16);
            loadVector(vf[3], frame + 0xc0 + 32);
            loadVector(vf[4], frame + 0xc0 + 48);
            loadVector(vf[5], int(AddressOf(self, pinPullX).address));
            for (int i = 0; turn(i < self->columns); i++)
            {
                for (int i2 = 0; turn(i2 < self->rows); i2++)
                {
                    if (n)
                    {
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->x += vector2->x;
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->y += vector2->y;
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->z += vector2->z;
                    }
                    else if (self->anchorFrame)
                    {
                        loadVector(vf[13], int(AddressOf(self, rest[i2].points[i]).address));
                        loadVector(vf[10], uint32_t(i2 * 256 + 0x70000000 + i * 16));
                        loadVector(vf[11], int(AddressOf(self, vel[i2].points[i]).address));
                        loadVector(vf[12], vector2.address);
                        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[13], 0), 15);
                        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[13], 1), 15);
                        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[13], 2), 15);
                        vu0::madd(ctx, vf[23], acc, vf[4], vu0::bc(vf[13], 3), 15);
                        vu0::add(ctx, vf[10], vf[0], vu0::bc(vf[0], 0), 1);
                        vu0::add(ctx, vf[11], vf[0], vu0::bc(vf[0], 0), 1);
                        storeVector(vf[23], int(AddressOf(self, gap6110[i2 * 256 + i * 16 + 5184]).address));
                        vu0::sub(ctx, vf[20], vf[23], vf[10], 15);
                        vu0::mul(ctx, acc, vf[12], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, vf[26], acc, vf[20], vf[5], 15);
                        vu0::mul(ctx, acc, vf[10], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, acc, acc, vf[11], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, vf[10], acc, vf[26], vu0::bc(vf[0], 3), 14);
                        vu0::mul(ctx, acc, vf[0], vu0::bc(vf[0], 0), 15);
                        vu0::msub(ctx, vf[11], acc, vf[26], vu0::bc(vf[0], 3), 14);
                        storeVector(vf[10], uint32_t(i2 * 256 + 0x70000000 + i * 16));
                        storeVector(vf[11], int(AddressOf(self, vel[i2].points[i]).address));
                    }
                    else
                    {
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->x += self->vel[i2].points[i].x;
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->y += self->vel[i2].points[i].y;
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->z += self->vel[i2].points[i].z;
                    }
                }
            }
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2514c0);
            int n2 = ((uint32_t(self->columns << 4) >> 2) << 2) + 0x70001000;
            vector3->y = 0.5f;
            vector3->z = 0.5f;
            for (int i = 0; turn(i < self->columns - 1); i++)
            {
                Float f2 = 0.3f + 0.2f * (Float(i) / Float(self->columns));
                Pointer<FVector>(i * 16 + 0x70001000)->y = f2;
                Pointer<FVector>(i * 16 + 0x70001000)->z = 1.0f - f2;
            }
            for (int i = 0; turn(i < 4 && !n); i++)
            {
                for (int i2 = 0; turn(i2 < self->columns - 1); i2++)
                {
                    for (int i3 = 0; turn(i3 < self->rows); i3++)
                    {
                        if (i3 >= 2)
                        {
                            vector3->x = 2.0f * self->links[i3].points[i2].x;
                            StretchBind2(i3 * 256 + 0x70000000 + i2 * 16, ((i3 - 2) << 8) + 0x70000000 + i2 * 16, vector3);
                        }
                        else
                            vector3->x = 0.0f;
                        *Pointer<uint32_t>(i2 * 16 + 0x70001000) = self->links[i3].points[i2].y.bits;
                        int n3 = i3 * 256 + 0x70000000;
                        StretchBind2(n3 + i2 * 16, n3 + ((i2 + 1) << 4), i2 * 16 + 0x70001000);
                    }
                }
                for (int i2 = 0; turn(i2 < self->rows); i2++)
                {
                    if (!self->anchorFrame)
                    {
                        int n3 = i2 << 8;
                        sceVu0CopyVector(n3 + 0x70000000, self.address + n3 + 272);
                    }
                    else
                        *Pointer<Quad>(i2 * 256 + 0x70000000) = *Pointer<Quad>(int(AddressOf(self, gap6110[i2 * 256 + 5184]).address));
                }
            }
            int bounds = self->bounds.address;
            if (bounds)
                CBound_UpDate(bounds);
            for (int i = 1; turn(i < self->columns); i++)
            {
                for (int i2 = 0; turn(i2 < self->rows); i2++)
                {
                    int bounds2 = self->bounds.address;
                    int n3 = 0;
                    Float f2 = 0.0f;
                    vector4->z = 0.0f;
                    vector4->y = 0.0f;
                    vector4->x = 0.0f;
                    Float f3 = 0.0f;
                    while (turn(bounds2))
                    {
                        if (*Pointer<uint32_t>(int(AddressOf(self, gap6110[i * 4 + i2 * 64 + 4160]).address)) & (1 << (*Pointer<uint32_t>(bounds2 + 4) & 31)) && callAt<int>(*Pointer<uint32_t>(*Pointer<uint32_t>(bounds2 + 296) + 12), bounds2, int((i2 << 8) + 0x70000000 + (i << 4)), n2))
                        {
                            f2 += 1.0f;
                            sceVu0AddVector(vector4.address, vector4.address, n2);
                            f3 += asFloat(*Pointer<uint32_t>(bounds2 + 48));
                            n3 = 1;
                        }
                        bounds2 = *Pointer<uint32_t>(bounds2);
                    }
                    if (n3)
                    {
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->x = vector4->x / f2;
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->y = vector4->y / f2;
                        Pointer<FVector>(i2 * 256 + 0x70000000 + i * 16)->z = vector4->z / f2;
                        self->links[i2].points[i].w = f3 / f2;
                    }
                    else
                        self->links[i2].points[i].w = -1.0f;
                }
            }
            *Pointer<Quad>(vector5.address) = *Pointer<Quad>(0x2514d0);
            for (int i = 0; turn(i < self->rows); i++)
            {
                int wind = self->wind;
                if (wind)
                {
                    CWind_GetWindNoise(wind, vector5);
                    sceVu0ScaleVector(vector5.address, vector5.address, self->windScale);
                }
                for (int i2 = 0; turn(i2 < self->columns); i2++)
                {
                    self->vel[i].points[i2].x += self->forceX + (Pointer<FVector>(i * 256 + 0x70000000 + i2 * 16)->x - self->prev[i].points[i2].x);
                    self->vel[i].points[i2].y += self->forceY + (Pointer<FVector>(i * 256 + 0x70000000 + i2 * 16)->y - self->prev[i].points[i2].y);
                    self->vel[i].points[i2].z += self->forceZ + (Pointer<FVector>(i * 256 + 0x70000000 + i2 * 16)->z - self->prev[i].points[i2].z);
                    sceVu0CopyVector(int(AddressOf(self, prev[i].points[i2]).address), i * 256 + 0x70000000 + i2 * 16);
                    sceVu0Normalize(vector3.address, int(AddressOf(self, vel[i].points[i2]).address));
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector3.address, int(AddressOf(self, normals[i].points[i2]).address));
                    if (sceVu0InnerProduct2 < 0.0f)
                        sceVu0InnerProduct2 *= -1.0f;
                    Float f2 = 0.6f + (1.0f - sceVu0InnerProduct2);
                    if (f2 > 1.0f)
                        f2 = 1.0f;
                    self->vel[i].points[i2].x += sceVu0InnerProduct2 * vector5->x;
                    self->vel[i].points[i2].y += sceVu0InnerProduct2 * vector5->y;
                    self->vel[i].points[i2].z += sceVu0InnerProduct2 * vector5->z;
                    self->vel[i].points[i2].x *= f2;
                    self->vel[i].points[i2].y *= f2;
                    self->vel[i].points[i2].z *= f2;
                    if (n)
                    {
                        self->vel[i].points[i2].x = 0.0f;
                        self->vel[i].points[i2].y = 0.0f;
                        self->vel[i].points[i2].z = 0.0f;
                    }
                    else
                    {
                        Float w = self->links[i].points[i2].w;
                        if (w > 0.0f)
                        {
                            self->vel[i].points[i2].x *= w;
                            self->vel[i].points[i2].y *= self->links[i].points[i2].w;
                            self->vel[i].points[i2].z *= self->links[i].points[i2].w;
                        }
                        if (Pointer<FVector>(i2 * 16 + (i * 256 + 0x70000000))->y <= floorY && self->floorOn)
                        {
                            Pointer<FVector>(i2 * 16 + (i * 256 + 0x70000000))->y = floorY;
                            self->vel[i].points[i2].x *= 0.4f;
                            self->vel[i].points[i2].z *= 0.4f;
                        }
                    }
                }
            }
            vector6->w = 0.0f;
            vector6->z = 0.0f;
            vector6->y = 0.0f;
            vector6->x = 0.0f;
            for (int i = 0; turn(i < self->columns); i++)
            {
                for (int i2 = 0; turn(i2 < self->rows); i2++)
                {
                    int n3 = i2 + 1;
                    int n4 = i2 - 1;
                    int n5 = i - 1;
                    int n6 = i + 1;
                    if (n4 < 0)
                        n4 = 0;
                    if (n5 < 0)
                        n5 = 0;
                    int rows = self->rows;
                    if (n3 >= rows)
                        n3 = rows - 1;
                    int columns = self->columns;
                    if (n6 >= columns)
                        n6 = columns - 1;
                    int n7 = i << 4;
                    sceVu0SubVector(frame + 0x140, (n3 << 8) + 0x70000000 + n7, (i2 << 8) + 0x70000000 + n7);
                    int n8 = i << 4;
                    sceVu0SubVector(frame + 0x150, (n4 << 8) + 0x70000000 + n8, (i2 << 8) + 0x70000000 + n8);
                    int n9 = (i2 << 8) + 0x70000000;
                    sceVu0SubVector(frame + 0x160, n9 + (n5 << 4), n9 + (i << 4));
                    int n10 = (i2 << 8) + 0x70000000;
                    sceVu0SubVector(frame + 0x170, n10 + (n6 << 4), n10 + (i << 4));
                    sceVu0OuterProduct(frame + 0x190, frame + 0x170, frame + 0x140);
                    sceVu0OuterProduct(frame + 0x1a0, frame + 0x150, frame + 0x170);
                    sceVu0OuterProduct(frame + 0x1b0, frame + 0x160, frame + 0x150);
                    sceVu0OuterProduct(frame + 0x1c0, frame + 0x140, frame + 0x160);
                    sceVu0AddVector(vector6.address, frame + 0x190, frame + 0x1a0);
                    sceVu0AddVector(vector6.address, vector6.address, frame + 0x1b0);
                    sceVu0AddVector(vector6.address, vector6.address, frame + 0x1c0);
                    sceVu0ScaleVector(vector6.address, vector6.address, self->normalScale);
                    sceVu0Normalize(int(AddressOf(self, normals[i2].points[i]).address), vector6.address);
                }
            }
            for (int i = 0; turn(i < self->rows); i++)
            {
                for (int i2 = 0; turn(i2 < self->columns); i2++)
                    *Pointer<Quad>(int(AddressOf(self, pos[i].points[i2]).address)) = *Pointer<Quad>(i * 256 + 0x70000000 + i2 * 16);
            }
        }
    }

    // CCloth::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_FUNCTION(0x13c530, "DrawVu1__6CClothFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CCloth_DrawVu12, (Pointer<CCloth> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        CCloth_CreateVUData(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36));
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36);
        return CVisualVu1_DrawVu1(self, a1, a2, a3, a4, a5, a7, 0);
    }

    // CCloth::InitParam(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13c9b0, "InitParam__6CClothFv", void, CCloth_InitParam, (Pointer<CCloth> self))
    {
        Frame<0x60> frame;
        self->rows = 16;
        self->columns = 16;
        self->word34 = 1.0f;
        self->word20 = 0;
        self->word28 = 0;
        self->word24 = 0;
        self->anchorFrame = nullptr;
        self->word40 = 0;
        self->word00 = 0;
        self->wind = 0;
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
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x251530);
        int i = 0;
        for (;;)
        {
            if (i >= self->rows)
            {
                self->bounds = nullptr;
                self->byte94 = 0;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < self->columns); i2++)
            {
                *Pointer<uint32_t>(int(AddressOf(self, gap6110[i2 * 4 + i * 64 + 4160]).address)) = 65535;
                int n = self.address + (i << 8) + (i2 << 4);
                sceVu0CopyVector(n + 272, frame + 0x50);
                sceVu0CopyVector(n + 4368, frame + 0x50);
                sceVu0CopyVector(n + 8464, frame + 0x50);
                sceVu0CopyVector(n + 12560, frame + 0x50);
                sceVu0CopyVector(n + 16656, frame + 0x50);
                sceVu0CopyVector(n + 20752, frame + 0x50);
                sceVu0CopyVector(n + 24848, frame + 0x50);
            }
            i++;
        }
    }

    // CBound::InCheck(float *, float *): it calls sceVu0ApplyMatrix, vuabs.
    DC_FUNCTION(0x13d250, "InCheck__6CBoundFPfPf", int, CBound_InCheck, (Pointer<CBound> self, Pointer<FVector> a1, Pointer<FVector> a2))
    {
        a2->x = a1->x - self->centerX;
        a2->y = a1->y - self->centerY;
        a2->z = a1->z - self->centerZ;
        a2->w = 0.0f;
        sceVu0ApplyMatrix(a2.address, int(AddressOf(self, m00).address), a2.address);
        Float x4 = a2->x;
        Float sizeX = self->sizeX;
        if (x4 > sizeX)
            return 0;
        Float y4 = a2->y;
        Float sizeY = self->sizeY;
        if (y4 > sizeY)
            return 0;
        Float z = a2->z;
        Float sizeZ = self->sizeZ;
        if (z > sizeZ)
            return 0;
        if (x4 < -sizeX)
            return 0;
        if (y4 < -sizeY)
            return 0;
        if (z < -sizeZ)
            return 0;
        a2->x = x4 * self->invSizeX;
        a2->y *= self->invSizeY;
        a2->z *= self->invSizeZ;
        Float vuabs2 = vuabs(a2);
        if (vuabs2 >= 1.0f)
            return 0;
        if (0.0f == vuabs2)
        {
            a2->x = self->sizeX;
            a2->y = self->sizeY;
            a2->z = self->sizeZ;
        }
        else
        {
            a2->x = a2->x * self->sizeX / vuabs2;
            a2->y = a2->y * self->sizeY / vuabs2;
            a2->z = a2->z * self->sizeZ / vuabs2;
        }
        a2->w = 0.0f;
        sceVu0ApplyMatrix(a2.address, int(AddressOf(self, gap034[12]).address), a2.address);
        a2->x += self->centerX;
        a2->y += self->centerY;
        a2->z += self->centerZ;
        a2->w = 1.0f;
        return 1;
    }

    // CBound::SetDir(CFrame *, float *, float *, float *, float, float): it calls CBound::ChangeDir.
    DC_FUNCTION(0x13d4c0, "SetDir__6CBoundFP6CFramePfPfPfff", void, CBound_SetDir3, (Pointer<CBound> self, int a1, int a2, int a3, int a4, Float a5, Float a6))
    {
        self->attached = Pointer<CFrame>(1);
        self->frame = Pointer<CFrame>(a1);
        self->frame2 = nullptr;
        CBound_ChangeDir(self, a2, a3, a4);
        Float sizeZ = self->sizeZ;
        self->sizeX = a5;
        self->sizeY = a6;
        self->sizeZ = sizeZ;
        if (self->sizeX > 0.0f)
            self->invSizeX = 1.0f / a5;
        if (self->sizeY > 0.0f)
            self->invSizeY = 1.0f / a6;
        if (self->sizeZ <= 0.0f)
            return;
        self->invSizeZ = 1.0f / sizeZ;
    }

    // CBound::ChangeDir(float *, float *, float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13d5c0, "ChangeDir__6CBoundFPfPfPf", void, CBound_ChangeDir, (int self, int a1, int a2, int a3))
    {
        sceVu0CopyVector(self + 240, a1);
        sceVu0CopyVector(self + 256, a2);
        sceVu0CopyVector(self + 272, a3);
    }

    // CBound::UpDateDir(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0SubVector, sceVu0CopyVector,
    // CBound::SetDir.
    DC_FUNCTION(0x13d630, "UpDateDir__6CBoundFv", void, CBound_UpDateDir, (Pointer<CBound> self))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> vector2(frame + 0x40);
        int frame2 = self->frame.address;
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, frame + 0x60);
            sceVu0ApplyMatrix(vector.address, frame + 0x60, int(AddressOf(self, endAX).address));
            sceVu0ApplyMatrix(vector2.address, frame + 0x60, int(AddressOf(self, endBX).address));
            self->upW = 0;
            sceVu0ApplyMatrix(frame + 0x50, frame + 0x60, int(AddressOf(self, gap110[0]).address));
            sceVu0SubVector(frame + 0x20, vector.address, vector2.address);
            self->centerX = (vector->x + vector2->x) / 2.0f;
            self->centerY = (vector->y + vector2->y) / 2.0f;
            self->centerZ = (vector->z + vector2->z) / 2.0f;
        }
        else
        {
            sceVu0CopyVector(frame + 0x50, int(AddressOf(self, gap110[0]).address));
            sceVu0SubVector(frame + 0x20, int(AddressOf(self, endAX).address), int(AddressOf(self, endBX).address));
            self->centerX = (self->endAX + self->endBX) / 2.0f;
            self->centerY = (self->endAY + self->endBY) / 2.0f;
            self->centerZ = (self->endAZ + self->endBZ) / 2.0f;
        }
        CBound_SetDir2(self, frame + 0x20, frame + 0x50);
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
    DC_FUNCTION(0x13d8a0, "SetDir__6CBoundFPf", void, CBound_SetDir, (Pointer<CBound> self, int a1))
    {
        sceVu0Normalize(int(AddressOf(self, dirX).address), a1);
        int n = int(AddressOf(self, dirX).address);
        Float vuabs2 = vuabs(n);
        Float dirY = self->dirY;
        self->dirY = 0.0f;
        Float vuabs3 = vuabs(n);
        self->dirY = dirY;
        Float f2 = 0.0f;
        Float f3;
        if (0.0f == vuabs3)
            f3 = 1.0f;
        else
        {
            f3 = self->dirZ / vuabs3;
            f2 = -self->dirX / vuabs3;
        }
        if (0.0f == vuabs2)
            vuabs2 = 1.0f;
        Float f4 = vuabs3 / vuabs2;
        Float f5 = self->dirY / vuabs2;
        sceVu0UnitMatrix(int(AddressOf(self, m00).address));
        self->m00 = f3;
        self->m01 = -f2 * f5;
        self->m02 = f2 * f4;
        self->m03 = 0;
        self->m10 = 0;
        self->m11 = -f4;
        self->m12 = -f5;
        self->m13 = 0;
        self->m20 = f2;
        self->m21 = f3 * f5;
        self->m22 = -f3 * f4;
        self->m23 = 0;
        sceVu0TransposeMatrix(int(AddressOf(self, gap034[12]).address), int(AddressOf(self, m00).address));
    }

    // CBound::UpDateDirPos(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector, sceVu0SubVector,
    // sceVu0ScaleVector, sceVu0AddVector, CBound::SetDir.
    DC_FUNCTION(0x13d9f0, "UpDateDirPos__6CBoundFv", void, CBound_UpDateDirPos, (Pointer<CBound> self))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        if (self->frame)
        {
            self->endAW = 1.0f;
            CFrame_GetLWMatrix(self->frame, frame + 0x20);
            sceVu0ApplyMatrix(vector.address, frame + 0x20, int(AddressOf(self, endAX).address));
        }
        else
            sceVu0CopyVector(vector.address, int(AddressOf(self, endAX).address));
        if (self->frame2)
        {
            self->endBW = 1.0f;
            CFrame_GetLWMatrix(self->frame2, frame + 0x20);
            sceVu0ApplyMatrix(vector2.address, frame + 0x20, int(AddressOf(self, endBX).address));
        }
        else
            sceVu0CopyVector(vector2.address, int(AddressOf(self, endBX).address));
        self->centerX = 0.5f * (vector->x + vector2->x);
        self->centerY = 0.5f * (vector->y + vector2->y);
        self->centerZ = 0.5f * (vector->z + vector2->z);
        sceVu0SubVector(frame + 0x80, vector2.address, vector.address);
        sceVu0ScaleVector(frame + 0x90, frame + 0x80, 0.5f * (self->stretchA - 1.0f));
        sceVu0ScaleVector(frame + 0xa0, frame + 0x80, 0.5f * (self->stretchB - 1.0f));
        sceVu0AddVector(vector2.address, vector2.address, frame + 0x90);
        sceVu0SubVector(vector.address, vector.address, frame + 0xa0);
        sceVu0SubVector(frame + 0x80, vector2.address, vector.address);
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
        CBound_SetDir(self, frame + 0x80);
    }

    // CBound::InitParam(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13dcf0, "InitParam__6CBoundFv", void, CBound_InitParam, (Pointer<CBound> self))
    {
        self->centerX = 0.0f;
        self->centerY = 0.0f;
        self->centerZ = 0.0f;
        self->centerW = 1.0f;
        self->word00 = 0;
        self->word04 = 0;
        self->word30 = Float(0.5f).bits;
        self->frame2 = nullptr;
        self->frame = nullptr;
        sceVu0CopyVector(int(AddressOf(self, endAX).address), int(AddressOf(self, centerX).address));
        sceVu0CopyVector(int(AddressOf(self, endBX).address), int(AddressOf(self, centerX).address));
        self->stretchB = 1.0f;
        self->stretchA = 1.0f;
    }

    // CBound::Sizeof(): a leaf (no calls).
    DC_FUNCTION(0x13de90, "Sizeof__6CBoundFv", int, CBound_Sizeof, (int self))
    {
        return 304;
    }

    // CMap::SetObject(int, CFrameVu1 *, int, int): it calls CObjectFrame::SetFrame.
    DC_FUNCTION(0x143870, "SetObject__4CMapFiP9CFrameVu1ii", int, CMap_SetObject2, (Pointer<CMap> self, int a1, int a2, int a3, int a4))
    {
        if (a1 >= 10 || a1 < 0)
            return 0;
        self->objects[a1].index = a4;
        self->objects[a1].category = a3;
        int n = int(AddressOf(self, objects[a1]).address);
        CObjectFrame_SetFrame(n, a2, 0);
        return n;
    }

    // CMap::SetObject(CFrameVu1 *, int, int): it calls CMap::SetObject.
    DC_FUNCTION(0x1438f0, "SetObject__4CMapFP9CFrameVu1ii", int, CMap_SetObject, (Pointer<CMap> self, int a1, int a2, int a3))
    {
        int i;
        for (i = 0; turn(i < 10); i++)
        {
            if (self->objects[i].index < 0)
                break;
        }
        if (i == 10)
            return 0;
        return CMap_SetObject2(self, i, a1, a2, a3);
    }

    // CMap::GetObject(int): a leaf (no calls).
    DC_FUNCTION(0x143980, "GetObject__4CMapFi", int, CMap_GetObject, (int self, int a1))
    {
        if (a1 < 10 && a1 >= 0)
            return self + a1 * 240 + 384;
        return 0;
    }

    // CMap::Draw(): a leaf (no calls).
    DC_FUNCTION(0x1439c0, "Draw__4CMapFv", void, CMap_Draw, (Pointer<CategoryAttr> self))
    {
        for (int i = 0; turn(i < 10); i++)
        {
            int category = Pointer<CMap>(self.address)->objects[i].category;
            if (category >= 0)
            {
                if (self[category].lodDistance0 > 0.0f && Pointer<CMap>(self.address)->drawFlag)
                    callAt<void>(Member(CMapObject, vtable, self.address + i * 240 + 544)->drawLOD, int(self.address + i * 240 + 384), int(self.address + category * 24), int(self[category].lodFirst), int(self[category].lodLast), 0);
                else
                    callAt<void>(Member(CMapObject, vtable, self.address + i * 240 + 544)->draw, int(self.address + i * 240 + 384), int(self.address + category * 24));
            }
        }
    }

    // CMap::Initialize(): it calls CMapObject::Initialize.
    DC_FUNCTION(0x143aa0, "Initialize__4CMapFv", void, CMap_Initialize, (Pointer<CategoryAttr> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            self[i].lodDistance0 = -1.0f;
            self[i].lodFirst = 0;
            self[i].lodLast = 3;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 10)
            {
                Pointer<CMap>(self.address)->drawFlag = 1;
                return;
            }
            loopTurned();
            CMapObject_Initialize(self.address + i * 240 + 384);
            i++;
        }
    }

    // CSound::GetSeInfTbl(): a leaf (no calls).
    DC_FUNCTION(0x143b60, "GetSeInfTbl__6CSoundFv", int, CSound_GetSeInfTbl, (int self))
    {
        return se_inf_tbl.address;
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x15fd30, "SkipSpace__FR9input_str", int, SkipSpace3, (Pointer<InputText> a0))
    {
        int text = a0->text;
        int pos3;
        for (pos3 = a0->pos; turn(pos3 < a0->size); pos3++)
        {
            if (CheckChar3(int8_t(*Pointer<uint8_t>(text + pos3))))
                break;
        }
        a0->pos = pos3;
        if (pos3 >= a0->size)
            return 0;
        return 1;
    }

    // PreProcess(input_str &): a leaf (no calls).
    DC_FUNCTION(0x15fe30, "PreProcess__FR9input_str", void, PreProcess2, (Pointer<InputText> a0))
    {
        int text = a0->text;
        int i = 0;
        while (turn(i < a0->size))
        {
            if (*Pointer<uint8_t>(text + i) == 47 && *Pointer<uint8_t>(text + i + 1) == 47)
            {
                while (turn(i < a0->size))
                {
                    int n = *Pointer<uint8_t>(text + i);
                    if (n == 10 || n == 13)
                        break;
                    *Pointer<uint8_t>(text + i) = 32;
                    i++;
                }
            }
            if (*Pointer<uint8_t>(text + i) == 47 && *Pointer<uint8_t>(text + i + 1) == 42)
            {
                for (;;)
                {
                    if (i >= a0->size)
                        goto L1;
                    loopTurned();
                    if (*Pointer<uint8_t>(text + i) == 42 && *Pointer<uint8_t>(text + i + 1) == 47)
                        break;
                    *Pointer<uint8_t>(text + i) = 32;
                    i++;
                }
                *Pointer<uint8_t>(text + i) = 32;
                *Pointer<uint8_t>(text + i + 1) = 32;
            }
            else
                i++;
        L1:
            ;
        }
    }

    // CNPCharacter::SetWait(int): it calls CNPCharacter::GetNextSeq.
    DC_FUNCTION(0x156410, "SetWait__12CNPCharacterFi", void, CNPCharacter_SetWait, (int self, int a1))
    {
        Pointer<NpcSeq> nextSeq(CNPCharacter_GetNextSeq(self));
        nextSeq->kind = 2;
        nextSeq->waitFrames = a1;
    }

    // CNPCharacter::GetNextSeq(): a leaf (no calls).
    DC_FUNCTION(0x156470, "GetNextSeq__12CNPCharacterFv", int, CNPCharacter_GetNextSeq, (Pointer<CNPCharacter> self))
    {
        int seqNext = self->seqNext;
        int n = int(AddressOf(self, seqs[seqNext]).address);
        self->seqNext = seqNext + 1;
        if (self->seqNext < 8)
            return n;
        self->seqNext = 0;
        return n;
    }

    // CNPCharacter::GetNowSeq(): a leaf (no calls).
    DC_FUNCTION(0x1564b0, "GetNowSeq__12CNPCharacterFv", int, CNPCharacter_GetNowSeq, (Pointer<CNPCharacter> self))
    {
        int seqNow = self->seqNow;
        return int(AddressOf(self, seqs[seqNow]).address);
    }

    // CNPCharacter::NextSeq(): it calls CNPCharacter::GetNowSeq, CNPCharacter::CheckSeq.
    DC_FUNCTION(0x1564d0, "NextSeq__12CNPCharacterFv", void, CNPCharacter_NextSeq, (Pointer<CNPCharacter> self))
    {
        Pointer<NpcSeq>(CNPCharacter_GetNowSeq(self))->kind = 0;
        if (!CNPCharacter_CheckSeq(self))
            return;
        self->seqNow++;
        if (self->seqNow < 8)
            return;
        self->seqNow = 0;
    }

    // CNPCharacter::Draw(): it calls MGGetAmbient, sceVu0CopyVector, MGSetAmbient, CCharacter::Draw.
    DC_FUNCTION(0x156540, "Draw__12CNPCharacterFv", void, CNPCharacter_Draw, (Pointer<CNPCharacter> self))
    {
        Frame<0x40> frame;
        Pointer<FVector> vector(frame + 0x30);
        if (!self->on)
            return;
        if (!self->rootFrame)
            return;
        if (self->fade <= 0.0f)
            return;
        MGGetAmbient(frame + 0x20);
        sceVu0CopyVector(vector.address, frame + 0x20);
        vector->x += self->ambientR;
        vector->y += self->ambientG;
        vector->z += self->ambientB;
        vector->w = self->fade;
        MGSetAmbient(vector);
        CCharacter_Draw(self);
        MGSetAmbient(frame + 0x20);
    }

    // CMapObject::FrameObjectOnOff(char *, int): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x157590, "FrameObjectOnOff__10CMapObjectFPci", void, CMapObject_FrameObjectOnOff, (Pointer<CMapObject> self, int a1, int a2))
    {
        if (!a1)
            return;
        for (int i = 0; turn(i < 4); i++)
        {
            int frames = self->frames[i].address;
            if (frames)
            {
                Pointer<CFrame> frame2(CFrame_SearchFrame(frames, a1));
                if (frame2)
                    frame2->attr.drawFlags = a2;
            }
        }
        int shadowFrame = self->shadowFrame;
        if (shadowFrame)
        {
            Pointer<CFrame> frame2(CFrame_SearchFrame(shadowFrame, a1));
            if (frame2)
                frame2->attr.drawFlags = a2;
        }
        int shadeFrame = self->shadeFrame;
        if (shadeFrame)
        {
            Pointer<CFrame> frame2(CFrame_SearchFrame(shadeFrame, a1));
            if (frame2)
                frame2->attr.drawFlags = a2;
        }
        int collisionFrame = self->collisionFrame;
        if (collisionFrame)
        {
            Pointer<CFrame> frame2(CFrame_SearchFrame(collisionFrame, a1));
            if (frame2)
                frame2->collisionFlags = a2;
        }
        int collisionFrame2 = self->collisionFrame2;
        if (!collisionFrame2)
            return;
        Pointer<CFrame> frame2(CFrame_SearchFrame(collisionFrame2, a1));
        if (!frame2)
            return;
        frame2->collisionFlags = a2;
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
    DC_FUNCTION(0x157700, "DrawLOD__10CMapObjectFPfiiPi", void, CMapObject_DrawLOD, (Pointer<CMapObject> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x30> frame;
        if (!self->shown)
            return;
        if (self->index < 0)
            return;
        CObjectFrame_DrawLOD(self, a1, a2, a3, frame + 0x2c);
        if (!a4)
            return;
        *Pointer<uint32_t>(a4) = *Pointer<uint32_t>(frame + 0x2c);
    }

    // set2DSprite(sceVif1Packet *, CTexture *, RECT *, RECT *, unsigned char): it calls set2DSprite.
    DC_FUNCTION(0x15f090, "set2DSprite__FP13sceVif1PacketP8CTextureP4RECTP4RECTUc", void, set2DSprite4, (int a0, int a1, Pointer<ScreenRect> a2, Pointer<ScreenRect> a3, int a4))
    {
        Frame<0x30> frame;
        Pointer<IntRect> intRect(frame + 0x10);
        Pointer<IntRect> intRect2(frame + 0x20);
        int height = a3->height;
        int width = a3->width;
        int y4 = a3->y;
        intRect2->x = a3->x;
        intRect2->y = y4;
        intRect2->w = width;
        intRect2->h = height;
        int height2 = a2->height;
        int width2 = a2->width;
        int y5 = a2->y;
        intRect->x = a2->x;
        intRect->y = y5;
        intRect->w = width2;
        intRect->h = height2;
        set2DSprite3(a0, a1, intRect, intRect2, a4);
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
        int n = command * 5;
        int n2 = n * 20 + self->tags;
        if (int(*Pointer<uint32_t>(n2 + 4)) >= 0)
        {
            int arg = CScriptInterpreter_GetArg(self, n2 + 4);
            if (!arg)
                return -1;
            if (arg < 0)
            {
                printf(int(0x29a028 /* "error at " */));
                printf(int(0x29a038 /* "%s\n" */), int(*Pointer<uint32_t>(self->tags + self->command * 100)));
                do
                {
                } while (turn(true));
            }
        }
        return self->command;
    }

    // CScriptInterpreter::SetTAG(TAG_PARAM *, int): a leaf (no calls).
    DC_FUNCTION(0x15f250, "SetTAG__18CScriptInterpreterFP9TAG_PARAMi", void, CScriptInterpreter_SetTAG, (Pointer<CScriptInterpreter> self, int a1, int a2))
    {
        self->tags = a1;
        self->tagCount = a2;
    }

    // CScriptInterpreter::SetFunction(SPI_FUNC_PARAM *, int): a leaf (no calls).
    DC_FUNCTION(0x15f260, "SetFunction__18CScriptInterpreterFP14SPI_FUNC_PARAMi", void, CScriptInterpreter_SetFunction, (Pointer<CScriptInterpreter> self, int a1, int a2))
    {
        self->functions = a1;
        self->functionCount = a2;
    }

    // CScriptInterpreter::SetScript(char *, int): it calls PreProcess.
    DC_FUNCTION(0x15f270, "SetScript__18CScriptInterpreterFPci", void, CScriptInterpreter_SetScript, (Pointer<CScriptInterpreter> self, int a1, int a2))
    {
        self->script = a1;
        self->scriptSize = a2;
        self->readPos = 0;
        self->bufferUsed = 0;
        self->command = -1;
        PreProcess2(self);
    }

    // CScriptInterpreter::ControlCode(): it calls SkipSpace, memcmp, printf, CScriptInterpreter::CallFunction.
    DC_FUNCTION(0x15f2f0, "ControlCode__18CScriptInterpreterFv", int, CScriptInterpreter_ControlCode, (Pointer<CScriptInterpreter> self))
    {
        Frame<0x40> frame;
        if (!SkipSpace3(self))
            return 0;
        int n = 1;
        if (!memcmp(self->script + self->readPos, 0x29a040 /* "if" */, 2))
        {
            n = 2;
            printf(int(0x29a048 /* "if\n" */));
        }
        if (n == 1)
            return 1;
        int n2;
        do
        {
            int readPos = self->readPos;
            n2 = *Pointer<uint8_t>(self->script + readPos);
            self->readPos = readPos + 1;
            int n3 = 1;
            if (self->scriptSize < self->readPos)
                n3 = 0;
            if (!n3)
                return 0;
        } while (turn(n2 != 40));
        if (!CScriptInterpreter_CallFunction(self, frame + 0x3c))
            return 0;
        if (!*Pointer<uint32_t>(frame + 0x3c))
        {
            int n3;
            do
            {
                int readPos = self->readPos;
                n3 = *Pointer<uint8_t>(self->script + readPos);
                self->readPos = readPos + 1;
                int n4 = 1;
                if (self->scriptSize < self->readPos)
                    n4 = 0;
                if (!n4)
                    return 0;
            } while (turn(n3 != 125));
        }
        return n;
    }

    // CScriptInterpreter::CallFunction(int *): it calls SkipSpace, CheckChar, strcmp, strcpy, strlen, atoi, atof,
    // dptofp.
    DC_FUNCTION(0x15f470, "CallFunction__18CScriptInterpreterFPi", int, CScriptInterpreter_CallFunction, (Pointer<CScriptInterpreter> self, int a1))
    {
        Frame<0x2e0> frame;
        Pointer<ScriptCallFunctionFrame> scriptCallFunctionFrame(frame + 0x0);
        if (!SkipSpace3(self))
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            int readPos = self->readPos;
            int n = *Pointer<uint8_t>(self->script + readPos);
            self->readPos = readPos + 1;
            int n2 = 1;
            if (self->scriptSize < self->readPos)
                n2 = 0;
            if (!n2)
                return 0;
            if (n == 41)
                break;
            if (n != 40 && n != 44)
            {
                if (!CheckChar3(int8_t(n)))
                    loopTurned();
                else
                {
                    Pointer<ScriptCallFunctionFrame>(i + scriptCallFunctionFrame.address)->name[0] = n;
                    i++;
                    loopTurned();
                }
            }
            else
            {
                Pointer<ScriptCallFunctionFrame>(i + scriptCallFunctionFrame.address)->name[0] = 0;
                i++;
                i2++;
                loopTurned();
            }
        }
        Pointer<ScriptCallFunctionFrame>(i + scriptCallFunctionFrame.address)->name[0] = 0;
        Pointer<ScriptCallFunctionFrame>(i + scriptCallFunctionFrame.address)->name[1] = 0;
        if (!self->functions)
            return -1;
        int n = 0;
        for (int i3 = 0; turn(i3 < self->functionCount); i3++)
        {
            if (!strcmp(*Pointer<uint32_t>(self->functions + i3 * 104), frame + 0x80))
            {
                n = self->functions + i3 * 104;
                break;
            }
        }
        if (!n)
            return -1;
        int i3;
        for (i3 = 0; turn(int(*Pointer<uint32_t>(i3 * 4 + n + 4)) >= 0); i3++)
        {
        }
        if (i3 != i2 || i2 >= 24)
            return -1;
        int i4 = 0;
        int i5 = self.address + self->bufferUsed + 24;
        int i6 = frame + 0x80;
        int i7 = 0;
        for (;;)
        {
            if (i7 >= i2)
            {
                *Pointer<uint32_t>(a1) = callAt<int>(*Pointer<uint32_t>(n + 100), int(frame + 0x280));
                return 1;
            }
            loopTurned();
            int n2 = 0;
            int n3;
            do
            {
                n3 = i6;
                i6++;
            } while (turn(*Pointer<uint8_t>(n3)));
            scriptCallFunctionFrame->argPlaces[i7] = i5;
            int n4 = *Pointer<uint32_t>(i7 * 4 + n + 4);
            if (n4 != 2)
            {
                if (n4 != 1)
                {
                    if (!n4)
                    {
                        strcpy(i5, i6);
                        n2 = ((strlen(i6) >> 2) + 1) << 2;
                    }
                }
                else
                {
                    *Pointer<uint32_t>(i5) = atoi(i6);
                    n2 = 4;
                }
            }
            else
            {
                *Pointer<uint32_t>(i5) = dptofp(atof(i6)).bits;
                n2 = 4;
            }
            i5 += n2;
            i4 += n2;
            i7++;
        }
    }

    // CScriptInterpreter::GetArg(int *): it calls SkipSpace, CheckChar, strcpy, strlen, atoi, atof, dptofp.
    DC_FUNCTION(0x15f790, "GetArg__18CScriptInterpreterFPi", int, CScriptInterpreter_GetArg, (Pointer<CScriptInterpreter> self, int a1))
    {
        Frame<0x1a0> frame;
        Pointer<ScriptGetArgFrame> scriptGetArgFrame(frame + 0x0);
        if (!SkipSpace3(self))
            return 0;
        int i;
        for (i = 0; turn(int(*Pointer<uint32_t>(a1 + i * 4)) >= 0); i++)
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
            int n = *Pointer<uint8_t>(self->script + readPos);
            self->readPos = readPos + 1;
            int n2 = 1;
            if (self->scriptSize < self->readPos)
                n2 = 0;
            if (!n2)
                return 0;
            if (n != 44)
            {
                scriptGetArgFrame->token[0] = n;
                i4 = 1;
            }
            else if (!SkipSpace3(self))
                return 0;
            do
            {
                int readPos2 = self->readPos;
                int n3 = *Pointer<uint8_t>(self->script + readPos2);
                self->readPos = readPos2 + 1;
                int n4 = 1;
                if (self->scriptSize < self->readPos)
                    n4 = 0;
                if (!n4)
                    return 0;
                if (n3 == 44 || !CheckChar3(int8_t(n3)))
                    break;
                Pointer<ScriptGetArgFrame>(i4 + scriptGetArgFrame.address)->token[0] = n3;
                i4++;
            } while (turn(true));
            Pointer<ScriptGetArgFrame>(i4 + scriptGetArgFrame.address)->token[0] = 0;
            int n3 = *Pointer<uint32_t>(a1 + i3 * 4);
            if (n3 != 2)
            {
                int i5 = 1;
                if (n3 != 1)
                {
                    if (n3)
                        return -1;
                    if (scriptGetArgFrame->token[0] != 34)
                        return -1;
                    do
                    {
                        int n4 = int8_t(*Pointer<uint8_t>(i5 + scriptGetArgFrame.address + 160));
                        if (n4 == 34)
                            break;
                        if (!n4)
                            return -1;
                        i5++;
                    } while (turn(true));
                    *Pointer<uint8_t>(i5 + scriptGetArgFrame.address + 160) = 0;
                    strcpy(*Pointer<uint32_t>(i3 * 4 + self.address + 1060), frame + 0xa1);
                    i2 += (((strlen(*Pointer<uint32_t>(i3 * 4 + self.address + 1060)) + 1) >> 2) + 1) << 2;
                }
                else
                {
                    int i6 = 0;
                    for (;;)
                    {
                        int token = Pointer<ScriptGetArgFrame>(i6 + scriptGetArgFrame.address)->token[0];
                        if (!token)
                            break;
                        loopTurned();
                        int n4 = int8_t(token);
                        if ((n4 < 48 || n4 >= 58) && n4 != 45)
                            return -1;
                        i6++;
                    }
                    int atoi2 = atoi(frame + 0xa0);
                    *Pointer<uint32_t>(*Pointer<uint32_t>(i3 * 4 + self.address + 1060)) = atoi2;
                    i2 += 4;
                }
            }
            else
            {
                int i5 = 0;
                for (;;)
                {
                    int token = Pointer<ScriptGetArgFrame>(i5 + scriptGetArgFrame.address)->token[0];
                    if (!token)
                        break;
                    loopTurned();
                    int n4 = int8_t(token);
                    if ((n4 < 48 || n4 >= 58) && n4 != 46 && n4 != 45)
                        return -1;
                    i5++;
                }
                Float dptofp2 = dptofp(atof(frame + 0xa0));
                *Pointer<uint32_t>(*Pointer<uint32_t>(i3 * 4 + self.address + 1060)) = dptofp2.bits;
                i2 += 4;
            }
        }
        return 1;
    }

    // CScriptInterpreter::SearchCommand(int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x15fb80, "SearchCommand__18CScriptInterpreterFPi", int, CScriptInterpreter_SearchCommand, (Pointer<CScriptInterpreter> self, int a1))
    {
        Frame<0x150> frame;
        if (!SkipSpace3(self))
            return 0;
        int i = 0;
        do
        {
            int readPos = self->readPos;
            int n = *Pointer<uint8_t>(self->script + readPos);
            self->readPos = readPos + 1;
            int n2 = 1;
            if (self->scriptSize < self->readPos)
                n2 = 0;
            if (!n2)
                return 0;
            if (!CheckChar3(int8_t(n)))
                break;
            *Pointer<uint8_t>(i + (frame + 0) + 80) = n;
            i++;
        } while (turn(true));
        *Pointer<uint8_t>(i + (frame + 0) + 80) = 0;
        int n = int8_t(*Pointer<uint8_t>(frame + 0x50));
        if (n < 65 || n >= 91)
        {
            *Pointer<uint32_t>(a1) = -1;
            return 1;
        }
        for (int i2 = 0; turn(i2 < self->tagCount); i2++)
        {
            if (!strcmp(*Pointer<uint32_t>(self->tags + i2 * 100), frame + 0x50))
            {
                *Pointer<uint32_t>(a1) = i2;
                return 1;
            }
        }
        if (!strcmp(frame + 0x50, 0x29a050 /* "end" */))
            return 0;
        *Pointer<uint32_t>(a1) = -1;
        return 1;
    }

    // EdGetLYf(int): it calls check_key_mode, CGamePad::GetLYf.
    DC_FUNCTION(0x1698f0, "EdGetLYf__Fi", Float, EdGetLYf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetLYf(GamePad);
        return Float(0.0f);
    }

    // EdPadOn(int, int): it calls check_key_mode, CGamePad::On.
    DC_FUNCTION(0x169940, "EdPadOn__Fii", int, EdPadOn, (int a0, int a1))
    {
        if (check_key_mode(a1))
            return CGamePad_On(GamePad, a0);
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
    DC_FUNCTION(0x169af0, "PadOn__Fi", int, PadOn, (int a0))
    {
        if (keylock())
            return 0;
        return EdPadOn(a0, 1);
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
    DC_FUNCTION(0x169b70, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", void, CameraAutoMove, (int a0, int a1, int a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        CCamera_GetRef(a0, vector);
        *Pointer<uint32_t>(frame + 0x50) = (asFloat(*Pointer<uint32_t>(a2)) - vector->x).bits;
        *Pointer<uint32_t>(frame + 0x58) = (asFloat(*Pointer<uint32_t>(a2 + 8)) - vector->z).bits;
        *Pointer<uint32_t>(frame + 0x54) = 0;
        CCameraFollow_SetDistance(a0, 0.1f + DistVector(frame + 0x50));
        Float f2 = 0.0f;
        Float distance = CCameraFollow_GetDistance(a0);
        Float f3 = distance - asFloat(*camera_near_dist);
        if (f3 < 0.0f)
            f2 = -f3 / 10.0f;
        if (f3 > 0.0f)
            f2 = f3 / 15.0f;
        if (f2 > 2.0f)
            f2 = 2.0f;
        if (f2 < 0.05f)
            f2 = 0.05f;
        if (f3 < 0.0f)
            f2 *= 2.0f;
        CCameraFollow_SetAngle(a0, atan2f(asFloat(*Pointer<uint32_t>(frame + 0x50)), asFloat(*Pointer<uint32_t>(frame + 0x58))));
        if (a3 < a4)
            CCameraFollow_AddAngle(a0, 0.2f * -f2);
        else
            CCameraFollow_AddAngle(a0, 0.2f * f2);
        Float distance2 = CCameraFollow_GetDistance(a0);
        if (distance2 < 0.8f * asFloat(*camera_near_dist))
            CCameraFollow_AddHeight(a0, 1.0f);
    }

    // CDebugFont::Draw(): it calls CTextureManager::GetTexture, openGiftag, sceVif1PkAddGsAD, MGGetFBuffTex,
    // closeGiftag, set2DSprite.
    DC_FUNCTION(0x13df40, "Draw__10CDebugFontFv", void, CDebugFont_Draw, (Pointer<CDebugFont> self))
    {
        Frame<0x140> frame;
        Pointer<IntRect> intRect(frame + 0xf0);
        Pointer<IntRect> intRect2(frame + 0x100);
        uint32_t x4 = self->x;
        uint32_t y4 = self->y;
        int boxW = self->boxW;
        int boxH = self->boxH;
        int i = int(AddressOf(self, gap01C[0]).address);
        portSite(0x13dfa8, {{21, uint32_t(self.address)}, {2, uint32_t(CTextureManager_GetTexture2(TexManager, 0x299068 /* "ankfnt24" */, -1))}});
        portSite(0x13dff0, {{2, uint32_t(CTextureManager_GetTexture2(TexManager, self->texName, -1))}, {22, uint32_t(boxW)}, {16, uint32_t(boxH)}});
        MGGetFBuffTex(frame + 0x130);
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                break;
            loopTurned();
            if (n == 32)
            {
                i2 += 8;
                i++;
            }
            else if (n == 10)
            {
                i3 += 16;
                i2 = 0;
                i++;
            }
            else
            {
                portSite(0x13e314, {{17, uint32_t(i)}, {18, uint32_t(i2)}, {19, uint32_t(i3)}});
                i2 += 8;
                i++;
            }
        }
        portSite(0x13e420);
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = boxW;
        intRect2->h = boxH;
        intRect->x = x4;
        intRect->y = y4;
        intRect->w = boxW - 1;
        intRect->h = boxH - 1;
        set2DSprite3(0, CTextureManager_GetTexture2(TexManager, self->texName, -1), intRect, intRect2, 64);
    }

    // CreateCollisionMDT(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc64, memcpy,
    // CDataAlloc2_1_::Alloc, __nw, CCollision::CreateBBox, memset, VectorMaxMin, PlaneNormal.
    DC_FUNCTION(0x127250, "CreateCollisionMDT__FPUiP14CDataAlloc2<1>", int, CreateCollisionMDT, (int a0, int a1))
    {
        Pointer<MdtHeader> n1_Alloc64(CDataAlloc2_1_Alloc64(a1, (*Pointer<uint32_t>(a0 + 8) >> 4) + 1));
        memcpy(n1_Alloc64.address, a0, *Pointer<uint32_t>(a0 + 8));
        Pointer<CCollisionMDT> operator_new2(operator_new(64, CDataAlloc2_1_Alloc(a1, 4)));
        if (operator_new2)
        {
            Pointer<CCollision>(operator_new2.address)->vtable = CCollisionVtable.address;
            Pointer<CCollision>(operator_new2.address)->vtable = CCollisionMDTVtable.address;
            operator_new2->mdtData = nullptr;
            operator_new2->polyList = 0;
            operator_new2->polyCount = 0;
        }
        operator_new2->mdtData = n1_Alloc64;
        CCollision_CreateBBox(operator_new2);
        int n = n1_Alloc64.address + n1_Alloc64->vertexOffset;
        uint32_t n2 = n1_Alloc64.address + n1_Alloc64->recordTableOffset;
        int n3 = n1_Alloc64.address + n1_Alloc64->polygonOffset;
        int i = n3 + 24;
        int n4 = *Pointer<uint32_t>(n3 + 20);
        int n1_Alloc = CDataAlloc2_1_Alloc(a1, uint32_t(n4 * 112) >> 4);
        int i2 = 0;
        for (;;)
        {
            int n5 = *Pointer<uint32_t>(n3 + 20);
            if (uint32_t(i2) >= uint32_t(n5))
            {
                operator_new2->polyList = n1_Alloc;
                operator_new2->polyCount = n5;
                return operator_new2.address;
            }
            loopTurned();
            *Pointer<Quad>(n1_Alloc + i2 * 112) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i) << 4));
            int n6 = n1_Alloc + i2 * 112 + 16;
            *Pointer<Quad>(n1_Alloc + i2 * 112 + 16) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i + 4) << 4));
            int n7 = n1_Alloc + i2 * 112 + 32;
            *Pointer<Quad>(n1_Alloc + i2 * 112 + 32) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i + 8) << 4));
            int n8 = *Pointer<uint32_t>(i + 12);
            if (n1_Alloc64->recordTableOffset && n8 >= 0)
                *Pointer<Quad>(n1_Alloc + i2 * 112 + 64) = *Pointer<Quad>(n2 + n8 * 16);
            else
                memset(n1_Alloc + i2 * 112 + 64, 0, 16);
            i += 20;
            VectorMaxMin2(n1_Alloc + i2 * 112 + 80, n1_Alloc + i2 * 112 + 96, n1_Alloc + i2 * 112, n6, n7);
            PlaneNormal(n1_Alloc + i2 * 112 + 48, n1_Alloc + i2 * 112, n6, n7);
            i2++;
        }
    }

    // CreateBBox(CBox3<f> *, float (*)[4], int): a leaf (no calls).
    DC_FUNCTION(0x1274e0, "CreateBBox__FP8CBox3<f>PA4_fi", void, CreateBBox, (Pointer<Box3> a0, Pointer<FVector> a1, int a2))
    {
        if (!a1)
        {
            a0->minX = 0.0f;
            a0->maxX = 0.0f;
            a0->minY = 0.0f;
            a0->maxY = 0.0f;
            a0->minZ = 0.0f;
            a0->maxZ = 0.0f;
            return;
        }
        a0->maxX = a1->x;
        a0->maxY = a1->y;
        a0->maxZ = a1->z;
        a0->minX = a1->x;
        a0->minY = a1->y;
        a0->minZ = a1->z;
        for (int i = 0; turn(i < a2); i++)
        {
            Float x4 = a1->x;
            if (a0->maxX < x4)
                a0->maxX = x4;
            Float y4 = a1->y;
            if (a0->maxY < y4)
                a0->maxY = y4;
            Float z = a1->z;
            if (a0->maxZ < z)
                a0->maxZ = z;
            Float x5 = a1->x;
            if (a0->minX > x5)
                a0->minX = x5;
            Float y5 = a1->y;
            if (a0->minY > y5)
                a0->minY = y5;
            Float z2 = a1->z;
            if (a0->minZ > z2)
                a0->minZ = z2;
            a1 = Pointer<FVector>(a1.address + 16);
        }
    }

    // CopyFrameVu1(CFrameVu1 *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nw, CFrameVu1::CFrameVu1,
    // CFrameVu1::__as, CopyFrameVu1, CFrame::SetParent.
    DC_FUNCTION(0x127610, "CopyFrameVu1__FP9CFrameVu1P14CDataAlloc2<1>", int, CopyFrameVu1, (Pointer<CFrameVu1> a0, int a1))
    {
        int n;
        if (!a0)
            n = 0;
        else
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(a1, 39);
            Pointer<CFrame> operator_new2(operator_new(624, n1_Alloc));
            if (operator_new2)
                operator_new2 = Pointer<CFrame>(CFrameVu1_construct(operator_new2));
            callAt<void>(operator_new2->vtable->initialize, int(operator_new2.address), n1_Alloc);
            CFrameVu1_assign(operator_new2, a0);
            for (Pointer<CFrame> child = a0->frame.child; turn(child); child = child->brother)
                CFrame_SetParent(CopyFrameVu1(child, a1), operator_new2);
            n = operator_new2.address;
        }
        return n;
    }

    // CopyFrame(CFrame *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, __nw, CFrame::CFrame, CFrame::__as,
    // CopyFrame, CFrame::SetParent.
    DC_FUNCTION(0x127700, "CopyFrame__FP6CFrameP14CDataAlloc2<1>", int, CopyFrame, (Pointer<CFrame> a0, int a1))
    {
        int n;
        if (!a0)
            n = 0;
        else
        {
            int n1_Alloc = CDataAlloc2_1_Alloc(a1, 38);
            Pointer<CFrame> operator_new2(operator_new(608, n1_Alloc));
            if (operator_new2)
                operator_new2 = Pointer<CFrame>(CFrame_construct(operator_new2));
            callAt<void>(operator_new2->vtable->initialize, int(operator_new2.address), n1_Alloc);
            CFrame_assign(operator_new2, a0);
            for (Pointer<CFrame> child = a0->child; turn(child); child = child->brother)
                CFrame_SetParent(CopyFrame(child, a1), operator_new2);
            n = operator_new2.address;
        }
        return n;
    }

    // CDataAlloc2<1>::Alloc64(int): it calls CDataAlloc2_1_::Align64, printf.
    DC_FUNCTION(0x127900, "Alloc64__14CDataAlloc2<1>Fi", int, CDataAlloc2_1_Alloc64, (Pointer<CDataAlloc2> self, int a1))
    {
        CDataAlloc2_1_Align64(self);
        int used = self->used;
        int n = self->base + (used << 4);
        self->used = used + a1;
        int used2 = self->used;
        int size = self->size;
        if (used2 < size)
            return n;
        printf(int(0x298dd0 /* "Alocation Error! %d/%d\n" */), used2, size);
        do
        {
        } while (turn(true));
    }

    // CDataAlloc2<1>::Align64(): it calls printf.
    DC_FUNCTION(0x127980, "Align64__14CDataAlloc2<1>Fv", void, CDataAlloc2_1_Align64, (Pointer<CDataAlloc2> self))
    {
        int used = self->used;
        int n = (self->base + (used << 4)) & 63;
        if (n)
            self->used = used + ((64 - n) >> 4);
        int used2 = self->used;
        int size = self->size;
        if (used2 < size)
            return;
        printf(int(0x298dd0 /* "Alocation Error! %d/%d\n" */), used2, size);
        do
        {
        } while (turn(true));
    }

    // CDataAlloc<1,1690000>::Alloc64(int): it calls CDataAlloc_1_1690000_::Align64, printf.
    DC_FUNCTION(0x127a00, "Alloc64__21CDataAlloc<1,1690000>Fi", int, CDataAlloc_1_1690000_Alloc64, (Pointer<CDataAlloc1690000> self, int a1))
    {
        CDataAlloc_1_1690000_Align64(self);
        int used = self->used;
        int n = self.address + (used << 4);
        self->used = used + a1;
        int used2 = self->used;
        if (used2 < 1690000)
            return n;
        printf(int(0x298dd0 /* "Alocation Error! %d/%d\n" */), used2, 1690000);
        do
        {
        } while (turn(true));
    }

    // CCloth::Initialize(CDataAlloc2<1> *): it calls CDataAlloc2_1_::Align64, CCloth::CreateVUData,
    // CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Alloc64, sceVu0CopyVector, sceVu0AddVector, sceVu0SubVector, vuabs.
    DC_FUNCTION(0x13cbf0, "Initialize__6CClothFP14CDataAlloc2<1>", void, CCloth_Initialize, (Pointer<CCloth> self, int a1))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<CDataAlloc2> dataAlloc2(a1);
        if (!dataAlloc2)
            dataAlloc2 = VisualData;
        CDataAlloc2_1_Align64(dataAlloc2);
        self->word24 = dataAlloc2->base + (dataAlloc2->used << 4);
        self->vuDataQwords = CCloth_CreateVUData(self, self->word24);
        CDataAlloc2_1_Alloc(dataAlloc2, self->vuDataQwords);
        self->word28 = CDataAlloc2_1_Alloc64(dataAlloc2, self->vuDataQwords);
        self->vuDataQwords = CCloth_CreateVUData(self, self->word28);
        for (int i = 0; turn(i < self->rows); i++)
        {
            *Pointer<uint32_t>(int(AddressOf(self, gap6110[i * 4 + 4096]).address)) = 0;
            for (int i2 = 0; turn(i2 < self->columns); i2++)
            {
                *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x251540);
                int n = self.address + i2 * 256 + i * 16;
                sceVu0CopyVector(n + 8464, frame + 0x80);
                sceVu0CopyVector(n + 16656, frame + 0x80);
                sceVu0CopyVector(n + 20752, frame + 0x80);
                sceVu0CopyVector(n + 12560, frame + 0x80);
                self->pos[i2].points[i].w = 1.0f;
                self->prev[i2].points[i].w = 1.0f;
            }
        }
        for (int i = 0; turn(i < self->columns); i++)
        {
            for (int i2 = 0; turn(i2 < self->rows); i2++)
            {
                int n = self.address + (i2 << 8) + (i << 4);
                int n2 = n + 4368;
                sceVu0CopyVector(n + 8464, n2);
                sceVu0CopyVector(n + 272, n2);
            }
        }
        *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x251550);
        int i = 0;
        int rows;
        for (;;)
        {
            rows = self->rows;
            if (i >= rows)
                break;
            loopTurned();
            sceVu0AddVector(vector.address, vector.address, int(AddressOf(self, rest[0].points[i]).address));
            i++;
        }
        self->anchorLocalX = vector->x / Float(rows);
        self->anchorLocalY = vector->y / Float(self->rows);
        self->anchorLocalZ = vector->z / Float(self->rows);
        self->anchorLocalW = 1.0f;
        for (int i2 = 0; turn(i2 < self->columns); i2++)
        {
            int i3 = 0;
            for (;;)
            {
                int rows2 = self->rows;
                if (i3 >= rows2)
                    break;
                loopTurned();
                int n = i3 + 1;
                int n2 = i3 - 1;
                int n3 = i2 - 1;
                int n4 = i2 + 1;
                if (n2 > 0)
                {
                    int n5 = i2 << 4;
                    sceVu0SubVector(frame + 0xa0, self.address + (i3 << 8) + n5 + 4368, self.address + (n2 << 8) + n5 + 4368);
                }
                else if (n >= rows2)
                {
                    int n5 = i2 << 4;
                    sceVu0SubVector(frame + 0xa0, self.address + (i3 << 8) + n5 + 4368, self.address + (n2 << 8) + n5 + 4368);
                }
                else
                {
                    int n5 = i2 << 4;
                    sceVu0SubVector(frame + 0xa0, self.address + (i3 << 8) + n5 + 4368, self.address + (n << 8) + n5 + 4368);
                }
                self->links[i3].points[i2].x = vuabs(frame + 0xa0);
                if (n4 >= self->columns)
                    sceVu0SubVector(frame + 0xa0, int(AddressOf(self, pos[i3].points[i2]).address), int(AddressOf(self, pos[i3].points[n3]).address));
                else
                    sceVu0SubVector(frame + 0xa0, int(AddressOf(self, pos[i3].points[i2]).address), int(AddressOf(self, pos[i3].points[n4]).address));
                self->links[i3].points[i2].y = vuabs(frame + 0xa0);
                i3++;
            }
        }
    }

    // CCloth::Initialize(MDT_HEADER *, CDataAlloc2<1> *): it calls sceVu0CopyVector, memcpy.
    DC_FUNCTION(0x13d050, "Initialize__6CClothFP10MDT_HEADERP14CDataAlloc2<1>", void, CCloth_Initialize2, (Pointer<CCloth> self, Pointer<MdtHeader> a1, int a2))
    {
        uint32_t n = a2;
        if (!a1)
            return;
        uint32_t n2 = a1.address + a1->vertexOffset;
        uint32_t n3 = a1.address + a1->vectorTableOffset;
        uint32_t n4 = a1.address + a1->recordTableOffset;
        int n5 = a1.address + a1->polygonOffset;
        uint32_t n6 = n5 + 16;
        uint32_t n7 = *Pointer<uint32_t>(n5 + 8);
        uint32_t n8 = 0;
        int i = 0;
        for (;;)
        {
            if (i >= self->rows)
            {
                callAt<void>(self->vtable->initializeAlloc, int(self.address), n);
                return;
            }
            loopTurned();
            int i2 = 0;
            for (;;)
            {
                int columns = self->columns;
                if (i2 >= columns)
                    break;
                loopTurned();
                uint32_t n9 = i2 + i * columns;
                int n10 = self.address + (i << 8) + (i2 << 4);
                sceVu0CopyVector(n10 + 4368, n2 + (n9 << 4));
                int n11 = n6;
                for (int i3 = 0; turn(i3 < int(n7)); i3++)
                {
                    int n12 = *Pointer<uint32_t>(n11 + 4);
                    int n13 = *Pointer<uint32_t>(n11 + 8);
                    memcpy(int(AddressOf(self, gap05C[4]).address), n4 + n13 * 96, 96);
                    int n14 = n11 + 12;
                    int i4 = n14;
                    for (int i5 = 0; turn(i5 < n12); i5++)
                    {
                        if (*Pointer<uint32_t>(i4) == n9)
                        {
                            n8++;
                            sceVu0CopyVector(n10 + 24848, n3 + (*Pointer<uint32_t>(i4 + 8) << 4));
                        }
                        i4 += 12;
                    }
                    n11 = n14 + n12 * 12;
                }
                i2++;
            }
            i++;
        }
    }

    // CDataAlloc<1,6000>::Alloc(int): it calls printf.
    DC_FUNCTION(0x143720, "Alloc__18CDataAlloc<1,6000>Fi", void, CDataAlloc_1_6000_Alloc, (Pointer<CDataAlloc6000> self, int a1))
    {
        int used = self->used;
        int n = used + a1;
        if (n < 6001)
        {
            self->used = n;
            return;
        }
        printf(int(0x2996b0 /* "Alocation Error! %d/%d\n" */), used, 6000);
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
        printf(int(0x2996b0 /* "Alocation Error! %d/%d\n" */), used2, 6000);
        do
        {
        } while (turn(true));
    }

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it calls
    // set3DSprite.
    DC_FUNCTION(0x15d470, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", void, set3DSprite2, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x20> frame;
        Pointer<SpriteRgba> spriteRgba(frame + 0x1c);
        *Pointer<uint32_t>(spriteRgba.address) = *Pointer<uint32_t>(0x2a1eec);
        spriteRgba->alpha = a7;
        set3DSprite3(a0, a1, a2, a3, a4, a5, a6, spriteRgba);
    }

    // CWind::CWind(): it calls rand.
    DC_FUNCTION(0x13b5e0, "__ct__5CWindFv", void, CWind_construct, (Pointer<CWind> self))
    {
        self->velocity = 0.0f;
        self->gust = Float(rand()) / 2.1474836e+09f;
    }

    // CCloth::CCloth(int, int, float): it calls CVisualVu1::CVisualVu1, CCloth::InitParam.
    DC_FUNCTION(0x13cb70, "__ct__6CClothFiif", int, CCloth_construct, (Pointer<CCloth> self, int a1, int a2, Float a3))
    {
        CVisualVu1_construct(self);
        self->vtable = CClothVtable;
        CCloth_InitParam(self);
        self->rows = a1;
        self->columns = a2;
        self->word34 = a3;
        return self.address;
    }

    // CBound::CBound(float, float, float): it calls CBound::InitParam, CBound::SetDir.
    DC_FUNCTION(0x13dd70, "__ct__6CBoundFfff", int, CBound_construct, (Pointer<CBound> self, Float a1, Float a2, Float a3))
    {
        Frame<0x40> frame;
        self->vtable = CBoundVtable.address;
        CBound_InitParam(self);
        self->sizeX = a1;
        self->sizeY = a2;
        self->sizeZ = a3;
        if (self->sizeX > 0.0f)
            self->invSizeX = 1.0f / a1;
        if (self->sizeY > 0.0f)
            self->invSizeY = 1.0f / a2;
        if (self->sizeZ > 0.0f)
            self->invSizeZ = 1.0f / a3;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x251570);
        CBound_SetDir(self, frame + 0x30);
        return self.address;
    }

    // CObject::CObject(): it calls CObject::CObject.
    DC_FUNCTION(0x143650, "__ct__7CObjectFv", void, CObject_construct, (int self))
    {
        CObject_construct2(self, 1.0f);
    }

    // CSHOT_EFFECT::CSHOT_EFFECT(): it calls CCharacter::CCharacter, __construct_array.
    DC_FUNCTION(0x143680, "__ct__12CSHOT_EFFECTFv", int, CSHOT_EFFECT_construct, (int self))
    {
        CCharacter_construct(self + 16);
        game_construct_array(self + 4544, 0x143530, 0, 4528, 8);
        return self;
    }

    // CHitMark::CHitMark(): it calls CObject::CObject.
    DC_FUNCTION(0x1436e0, "__ct__8CHitMarkFv", int, CHitMark_construct, (Pointer<CHitMark> self))
    {
        CObject_construct(self);
        self->vtable = CHitMarkVtable.address;
        return self.address;
    }

    // CDataAlloc2<1>::CDataAlloc2<1>(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x143820, "__ct__14CDataAlloc2<1>Fv", int, CDataAlloc2_1_construct, (int self))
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
        self->script = 0;
        self->script = 0;
        self->scriptSize = 0;
        self->readPos = 0;
        self->bufferUsed = 0;
        self->command = -1;
        self->tags = 0;
        self->functions = 0;
    }

    // CCloth::DrawVu1(unsigned int *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_FUNCTION(0x13c470, "DrawVu1__6CClothFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CCloth_DrawVu1, (Pointer<CCloth> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        CCloth_CreateVUData(self, *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36));
        self->vuData = *Pointer<uint32_t>((*DBuffID << 2) + self.address + 36);
        return CVisualVu1_DrawVu12(self, a1, a2, a3, a4, a5, a7, 0);
    }
    DC_REPLACED(0x13c470);

    // CCloth::CreateVUData(unsigned int *): it calls SetMaterial, CTextureManager::GetTexture, SetTEX0.
    DC_FUNCTION(0x13c5f0, "CreateVUData__6CClothFPUi", int, CCloth_CreateVUData, (Pointer<CCloth> self, int a1))
    {
        Frame<0x100> frame;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x2514e0);
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x2514f0);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x251500);
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x251510);
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x251520);
        *Pointer<uint32_t>(frame + 0xb0) = 0x3e99999a;
        *Pointer<uint32_t>(frame + 0xb4) = 0x3e99999a;
        *Pointer<uint32_t>(frame + 0xb8) = 0x3e99999a;
        *Pointer<uint32_t>(frame + 0xbc) = 0;
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(frame + 0x90);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(frame + 0x90);
        int n = 0;
        int setMaterial = SetMaterial(a1, frame + 0xa0);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, AddressOf(self, byte94), -1));
        int n2;
        if (texture2)
            n2 = setMaterial + SetTEX0(a1 + (setMaterial << 2), texture2->tex0, texture2->tex1);
        else
            n2 = setMaterial + SetTEX0(a1 + (setMaterial << 2), 0, 0);
        for (int i = 0; turn(i < self->rows - 1); i++)
        {
            int columns = self->columns;
            *Pointer<Quad>(a1 + n2 * 4) = *Pointer<Quad>(frame + 0x80);
            *Pointer<uint32_t>(a1 + ((n2 + 4) << 2)) = (columns * 2) | 32768;
            *Pointer<uint32_t>(a1 + ((n2 + 4) << 2) + 4) = 0x302e4000;
            *Pointer<uint32_t>(a1 + ((n2 + 4) << 2) + 8) = 1042;
            *Pointer<uint32_t>(a1 + ((n2 + 4) << 2) + 12) = 0;
            *Pointer<uint32_t>(a1 + ((n2 + 8) << 2)) = columns * 2;
            *Pointer<uint32_t>(a1 + ((n2 + 8) << 2) + 4) = 4;
            *Pointer<uint32_t>(a1 + ((n2 + 8) << 2) + 8) = 0;
            *Pointer<uint32_t>(a1 + ((n2 + 8) << 2) + 12) = 0;
            int i2 = a1 + ((n2 + 12) << 2);
            int n3 = columns << 5;
            int i3 = i2 + n3;
            int i4 = i3 + n3;
            if (*Pointer<uint32_t>(int(AddressOf(self, gap6110[i * 4 + 4096]).address)))
            {
                for (int i5 = 0; turn(i5 < (columns * 2) >> 1); i5++)
                {
                    *Pointer<Quad>(i2) = *Pointer<Quad>(int(AddressOf(self, pos[i + 1].points[i5]).address));
                    *Pointer<Quad>(i3) = *Pointer<Quad>(int(AddressOf(self, normals[i + 1].points[i5]).address));
                    *Pointer<Quad>(i4) = *Pointer<Quad>(int(AddressOf(self, gap6110[(i + 1) * 256 + i5 * 16]).address));
                    *Pointer<Quad>(i2 + 16) = *Pointer<Quad>(int(AddressOf(self, pos[i].points[i5]).address));
                    i2 += 32;
                    *Pointer<Quad>(i3 + 16) = *Pointer<Quad>(int(AddressOf(self, normals[i].points[i5]).address));
                    i3 += 32;
                    *Pointer<Quad>(i4 + 16) = *Pointer<Quad>(int(AddressOf(self, gap6110[i * 256 + i5 * 16]).address));
                    i4 += 32;
                }
            }
            else
            {
                for (int i5 = 0; turn(i5 < (columns * 2) >> 1); i5++)
                {
                    *Pointer<Quad>(i2) = *Pointer<Quad>(int(AddressOf(self, pos[i].points[i5]).address));
                    *Pointer<Quad>(i3) = *Pointer<Quad>(int(AddressOf(self, normals[i].points[i5]).address));
                    *Pointer<Quad>(i4) = *Pointer<Quad>(int(AddressOf(self, gap6110[i * 256 + i5 * 16]).address));
                    *Pointer<Quad>(i2 + 16) = *Pointer<Quad>(int(AddressOf(self, pos[i + 1].points[i5]).address));
                    i2 += 32;
                    *Pointer<Quad>(i3 + 16) = *Pointer<Quad>(int(AddressOf(self, normals[i + 1].points[i5]).address));
                    i3 += 32;
                    *Pointer<Quad>(i4 + 16) = *Pointer<Quad>(int(AddressOf(self, gap6110[(i + 1) * 256 + i5 * 16]).address));
                    i4 += 32;
                }
            }
            *Pointer<uint32_t>(a1 + ((n2 + 3) << 2)) |= (columns * 6 + 2) << 16;
            if (!n)
            {
                *Pointer<Quad>(a1 + ((n2 + 12 + columns * 24) << 2)) = *Pointer<Quad>(frame + 0x60);
                n = 1;
            }
            else
                *Pointer<Quad>(a1 + ((n2 + 12 + columns * 24) << 2)) = *Pointer<Quad>(frame + 0x70);
            n2 = n2 + 12 + columns * 24 + 4;
        }
        *Pointer<Quad>(a1 + n2 * 4) = *Pointer<Quad>(frame + 0x50);
        int n3 = n2 + 4;
        int n4 = n3 & 3;
        if (n3 >= 0)
            return ((n2 + 4) >> 2) + (n4 != 0);
        if (n4)
            return ((n2 + 4) >> 2) + (n4 - 4 != 0);
        return ((n2 + 4) >> 2) + (n4 != 0);
    }
    DC_REPLACED(0x13c5f0);

    // openGiftag(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag.
    DC_FUNCTION(0x13dea0, "openGiftag__FP13sceVif1Packet", void, openGiftag, (int a0))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *g_GiftagAD.as<Quad>());
    }
    DC_REPLACED(0x13dea0);

    // closeGiftag(sceVif1Packet *): it calls sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x13df00, "closeGiftag__FP13sceVif1Packet", void, closeGiftag, (int a0))
    {
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x13df00);
}
