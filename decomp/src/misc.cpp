// Small routines of their own: CBound's direction, the editor's key lock check, the
// texture filter switch, CheckChar.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        constexpr int16_t kBilinear = -0x7908;   // gp: 0x2A1EE8, the sprites' texture filter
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
        *Pointer<uint32_t>(0x2a1ee8) = on;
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
        uint32_t n = self;
        sceVu0ScaleVector(out, n + 16, asFloat(*Pointer<uint32_t>(n + 32)) * asFloat(*Pointer<uint32_t>(n)));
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
        uint32_t n = self;
        int n2 = *Pointer<uint32_t>(n + 8);
        int n3 = n2 + a1;
        int n4 = *Pointer<uint32_t>(n + 12);
        if (n4 >= n3)
        {
            int n5 = *Pointer<uint32_t>(n) + (n2 << 4);
            *Pointer<uint32_t>(n + 8) = n3;
            return n5;
        }
        printf(int(0x298dd0), n2, n4);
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
        return ((item < 81 ? item + 175 : item - 81) << 3) + 0x27de50;
    }

    // void CBound::UpDate(): its direction (+ 0xE0: 1 UpDateDir, 2 UpDateDirPos; guest code), then the next bound in
    // its list (+ 0x00), recursively. s0 this; v1 the last kind compared with.
    void boundUpDate(const Call &call, uint32_t from)
    {
        auto &r = call.ctx->r;
        bool recursed = false; // the generated code's (Call::recursedReturn)
        switch (from)
        {
        case 0x13dcac:
        case 0x13dcbc: goto next;
        case 0x13dcd0: goto done;
        default: break;
        }
        {
            call.open(0x20, {{31, 0x10}, {16, 0}});
            r[16] = r[4];
            const uint32_t kind = DC_FIELD(CBound, attached, call.ram, r[4].uw[0]);
            r[5].ud[0] = sx(kind);
            r[3].ud[0] = 2;
            if (kind == 2)
            {
                if (call.callGuest(8, 0x13d9f0, 0x13dcbc))
                    return;
            }
            else
            {
                r[3].ud[0] = 1;
                if (kind == 1 && call.callGuest(8, 0x13d630, 0x13dcac))
                    return;
            }
        }
    next:
        r[4].ud[0] = sx(DC_FIELD(CBound, word00, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            recursed = true;
            if (call.callSite(8, 0x13dc70, 0x13dcd0))
                return;
            boundUpDate(call, 0);
            if (call.left())
                return;
            if (call.recursionReturned(0x13dcd0))
                return;
        }
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
        call.recursedReturn(recursed, {0x13dcd0});
    }
    DC_FUNCTION(0x13dc70, "UpDate__6CBoundFv", void, CBound_UpDate, (Pointer<CBound> self))
    {
        uint32_t attached = self->attached;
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
        uint32_t n = self;
        return (*Pointer<uint32_t>(n + 4532) ^ *Pointer<uint32_t>(n + 4536)) != 0;
    }

    // int StatusErrCheck(int mask): the current character's (byte + 4 of the user status) status bits (+ 0x42C8 + 4
    // per character) against the mask: 1, or 0 (the low doubleword only, as MOVZ leaves it). v1 the bits & mask.
    DC_FUNCTION(0x1b1930, "StatusErrCheck__Fi", int, StatusErrCheck, (int mask))
    {
        uint32_t dunStatus = world().dunStatus;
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
        return CGamePad_Down(0x1cbc540, pad);
    }

    // void MenuTextureReload(int i): the menu texture's file reloaded (0x12E280, then 0x133070 with the menu's texture
    // list at 0x1C75870, the file and i). s0 i.
    DC_FUNCTION(0x22d0e0, "MenuTextureReload__Fi", void, MenuTextureReload, (int i))
    {
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), i);
    }

    // int CUserStatus::CheckLife(): the current character's (byte + 4) life: alive when its HP (+ 0x12 + 2 per
    // character) is above 0, unless its half-word at + 0x8A68 is set and + 0x8A5C is not above 0. 1, or v0 cleared
    // whole. a1 the
    // character times 2, v1 this plus it, at v1 + 0x10000 (the original's lui).
    DC_FUNCTION(0x1be890, "CheckLife__11CUserStatusFv", int, CUserStatus_CheckLife, (int self))
    {
        uint32_t n = self;
        int n2 = *Pointer<int8_t>(n + 4) << 1;
        int n3 = n2 + n;
        if (*Pointer<int16_t>(n3 + 35432) && *Pointer<int16_t>(n3 + 35420) <= 0)
            return 0;
        if (*Pointer<int16_t>(n2 + n + 18) > 0)
            return 1;
        return 0;
    }

    // CSound::GetMidiState(): its MIDI state's address (0x1CE8240).
    DC_FUNCTION(0x143b50, "GetMidiState__6CSoundFv", int, CSound_GetMidiState, (int self))
    {
        return 0x1ce8240;
    }

    // int GetNumberKeta(int n): n's decimal digits (n / 10 until below 10, HI/LO as the last DIV leaves them).
    DC_FUNCTION(0x22df00, "GetNumberKeta__Fi", int, GetNumberKeta, (int n))
    {
        int i = 1;
        for (;;)
        {
            if (n < 10)
                return i;
            loopTurned();
            n = n / 10;
            i++;
        }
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
        return i * 40 + (GetMenuLangFlag() * 560 + 0x2945a0);
    }

    // CFrame *CMapObject::GetCollisionFrame(): its collision frame (+ 0xD0), when it has collision (+ 0xC4), placed
    // as the object: its matrix (+ 0x10, 0x127EE0), position (+ 0x60, CFrame::SetPosition 0x128DC0... as called),
    // rotation (+ 0x90, 0x127F50). nullptr: v0 cleared whole. s0 this.
    DC_FUNCTION(0x1574f0, "GetCollisionFrame__10CMapObjectFv", int, CMapObject_GetCollisionFrame, (Pointer<CMapObject> self))
    {
        if (!self->shown)
            return 0;
        int n = *Pointer<uint32_t>(self.address + 208);
        if (!n)
            return 0;
        CFrame_SetPosition(n, self.address + 16);
        CFrame_SetRotation(*Pointer<uint32_t>(self.address + 208), asFloat(*Pointer<uint32_t>(self.address + 96)), asFloat(*Pointer<uint32_t>(self.address + 100)), asFloat(*Pointer<uint32_t>(self.address + 104)));
        CFrame_SetScale2(*Pointer<uint32_t>(self.address + 208), asFloat(*Pointer<uint32_t>(self.address + 144)), asFloat(*Pointer<uint32_t>(self.address + 148)), asFloat(*Pointer<uint32_t>(self.address + 152)));
        return self->collisionFrame;
    }

    // int FrameOnOff(CFrame *root, char *name, int on): the named frame's (SearchFrame) on/off half-word (+ 0xB0).
    // v0 cleared whole either way. s0 on.
    DC_FUNCTION(0x17dd40, "FrameOnOff__FP6CFramePci", int, FrameOnOff, (int root, int name, int on))
    {
        if (!root)
            return 0;
        if (!name)
            return 0;
        int frame2 = CFrame_SearchFrame(root, name);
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
            return *Pointer<uint32_t>((sndSeBankTable << 2) + 0x2a1ed8) + (n - 100) * 6;
        if (se >= 300 && se < 400)
        {
            int sndSeMapTable = w.sndSeMapTable;
            if (sndSeMapTable >= 0)
            {
                int n2 = *Pointer<uint32_t>((sndSeMapTable << 2) + 0x265ba0);
                if (n2)
                    return n2 + (n - 300) * 3 * 2;
            }
        }
        if (se >= 400 && se < 500)
        {
            int sndVoiceNo = w.sndVoiceNo;
            if (sndVoiceNo >= 0)
            {
                int n3 = *Pointer<uint32_t>((sndVoiceNo << 2) + 0x266580);
                if (n3)
                    return n3 + (n - 400) * 3 * 2;
            }
        }
        return n * 6 + 0x25dfb0;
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
            itemIconTexture = w.weaponIconTexture;
        return itemIconTexture;
    }

    // GetMenuTextureDir(): a leaf (no calls).
    DC_FUNCTION(0x22b9f0, "GetMenuTextureDir__Fv", int, GetMenuTextureDir, ())
    {
        return 0x294460;
    }

    // GetNowSelectLanguage(int): a leaf (no calls).
    DC_FUNCTION(0x22ba10, "GetNowSelectLanguage__Fi", int, GetNowSelectLanguage, (int a0))
    {
        if (a0 < 0 || a0 >= 7)
            a0 = 0;
        return *Pointer<uint32_t>((a0 << 2) + 0x294470);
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
        if (!a0 || !a1)
            return -1;
        GetPathReadDifferntLang(0x1da8fd0);
        strcat(0x1da8fd0, a0);
        LoadFileBG(0x1da8fd0, a1, frame + 0x3c);
        return Pointer<FileSize>(frame + 0x3c)->size;
    }

    // MenuTextureDelete(int *): it calls CTextureManager::DeleteTextureBlock, printf.
    DC_FUNCTION(0x22d130, "MenuTextureDelete__FPi", void, MenuTextureDelete, (int a0))
    {
        int i = 0;
        for (;;)
        {
            int n = a0 + (i << 2);
            int n2 = *Pointer<uint32_t>(n);
            if (n2 == -1)
                return;
            loopTurned();
            CTextureManager_DeleteTextureBlock(0x1c75870, n2);
            printf(int(0x29f180), int(*Pointer<uint32_t>(n)));
            i++;
        }
    }

    // AllFillBoxForMenu(unsigned char, unsigned char, unsigned char, unsigned char): it calls MGFillBox.
    DC_FUNCTION(0x22d1b0, "AllFillBoxForMenu__FUcUcUcUc", int, AllFillBoxForMenu, (int a0, int a1, int a2, int a3))
    {
        Frame<0x20> frame;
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
        Pointer<IntRect>(frame + 0x10)->x = 0;
        Member(IntRect, y, frame + 0x14) = 0;
        Member(IntRect, w, frame + 0x18) = Float(Float::raw(0x2800)).bits;
        Member(IntRect, h, frame + 0x1c) = Float(Float::raw(0x1c00)).bits;
        return MGFillBox(frame + 0x10, n, n2, n3, n4);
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
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29f198, -1));
        if (!texture2)
            return;
        int vif1Packet = GetVif1Packet();
        CTextureManager_ReloadTexture(0x1c75870, vif1Packet, int16_t(texture2->group));
        *Pointer<uint8_t>(texture2.address + 44) &= -5;
        Pointer<GsTexaReg> gsTexaReg(frame + 0x48);
        gsTexaReg->value = *Pointer<uint64_t>(0x2a23f0);
        *Pointer<uint8_t>(frame + 0x49) = (*Pointer<uint8_t>(frame + 0x49) & -129) | 128;
        *Pointer<uint8_t>(frame + 0x48) = 128;
        MGSetGsTEXA(gsTexaReg);
        int vif1Packet2 = GetVif1Packet();
        int n = a0 & 255;
        set2DSprite6(vif1Packet2, texture2, 0x1da6a90, 0x1da6a90, n, n, n, a1 & 255);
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
        int n3 = *Pointer<uint32_t>(a0);
        if (n3 >= a4)
            return;
        if (a4 >= int(n3 + *Pointer<uint32_t>(a2)))
            return;
        *Pointer<uint32_t>(a2) = a4 - n3;
    }

    // GetWeaponDataInfo(int): a leaf (no calls).
    DC_FUNCTION(0x1d0d90, "GetWeaponDataInfo__Fi", int, GetWeaponDataInfo, (int a0))
    {
        if (a0 < 0)
            return 0;
        return a0 * 76 + 0x27a6c0;
    }

    // GetItemTypeInfo(int, char *): it calls GetCommonItemInfo.
    DC_FUNCTION(0x1d0e30, "GetItemTypeInfo__FiPc", int, GetItemTypeInfo, (int a0, int a1))
    {
        if (a0 <= 0)
            return -1;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        *Pointer<uint8_t>(a1) = commonItemInfo->kind;
        return int16_t(commonItemInfo->index);
    }

    // GetItemData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0e80, "GetItemData__Fi", int, GetItemData, (int a0))
    {
        Frame<0x20> frame;
        int itemTypeInfo = GetItemTypeInfo(a0, frame + 0x1c);
        if (int8_t(*Pointer<uint8_t>(frame + 0x1c)) == 1 && itemTypeInfo >= 0)
            return itemTypeInfo * 20 + 0x27d0a0;
        return 0;
    }

    // GetAttachData(int): it calls GetItemTypeInfo.
    DC_FUNCTION(0x1d0ef0, "GetAttachData__Fi", int, GetAttachData, (int a0))
    {
        Frame<0x20> frame;
        int itemTypeInfo = GetItemTypeInfo(a0, frame + 0x1c);
        if (!*Pointer<uint8_t>(frame + 0x1c) && itemTypeInfo >= 0)
            return (itemTypeInfo << 5) + 0x27ca60;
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
        self->positionX = a1.bits;
        self->positionY = a2.bits;
        self->positionZ = a3.bits;
    }

    // CMapParts::SetRotation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x19a830, "SetRotation__9CMapPartsFfff", void, CMapParts_SetRotation, (Pointer<CMapParts> self, Float a1, Float a2, Float a3))
    {
        self->rotationX = a1.bits;
        self->rotationY = a2.bits;
        self->rotationZ = a3.bits;
    }

    // LoadMDSFile(unsigned int *, int, int): it calls LoadMDSFile.
    DC_FUNCTION(0x1274a0, "LoadMDSFile__FPUiii", int, LoadMDSFile, (int a0, int a1, int a2))
    {
        return LoadMDSFile2(a0, 0x2ab010, a1, 0, 0);
    }

    // LoadLODData(CFrameVu1 **, char **, unsigned int *, int): a leaf (no calls).
    DC_FUNCTION(0x1277f0, "LoadLODData__FPP9CFrameVu1PPcPUii", void, LoadLODData, (int a0, int a1, int a2, int a3))
    {

    }

    // LoadCollisionFile(unsigned int *): it calls LoadCollisionFile.
    DC_FUNCTION(0x127800, "LoadCollisionFile__FPUi", int, LoadCollisionFile, (int a0))
    {
        return LoadCollisionFile2(a0, 0x2ab010);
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
            int pos = a0->pos;
            int n = *Pointer<uint8_t>(a0->text + pos);
            a0->pos = pos + 1;
            int n2 = 1;
            if (int(a0->size) < int(a0->pos))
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
            if (!strcmp(Pointer<InfoCommandDef>(i2 * 68 + 0x250f60)->name, frame + 0x50))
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
        int pos;
        for (pos = a0->pos; turn(pos < int(a0->size)); pos++)
        {
            if (CheckChar(int8_t(*Pointer<uint8_t>(text + pos))))
                break;
        }
        a0->pos = pos;
        if (pos >= int(a0->size))
            return 0;
        return 1;
    }

    // PreProcess(input_str &): a leaf (no calls).
    DC_FUNCTION(0x13b270, "PreProcess__FR9input_str", void, PreProcess, (Pointer<InputText> a0))
    {
        int text, i, n, n2, n3, n4, n5, n6;
        text = a0->text;
        i = 0;
        for (;;)
        {
            if (i >= int(a0->size))
                return;
            loopTurned();
            n = text + i;
            if (*Pointer<uint8_t>(n) == 47 && *Pointer<uint8_t>(n + 1) == 47)
            {
                while (turn(i < int(a0->size)))
                {
                    n2 = text + i;
                    n3 = *Pointer<uint8_t>(n2);
                    if (n3 == 10 || n3 == 13)
                        break;
                    *Pointer<uint8_t>(n2) = 32;
                    i++;
                }
            }
            n4 = text + i;
            if (*Pointer<uint8_t>(n4) == 47 && *Pointer<uint8_t>(n4 + 1) == 42)
            {
                for (;;)
                {
                    if (i >= int(a0->size))
                        goto L1;
                    loopTurned();
                    n5 = text + i;
                    if (*Pointer<uint8_t>(n5) == 42)
                    {
                        n6 = n5 + 1;
                        if (*Pointer<uint8_t>(n5 + 1) == 47)
                            break;
                    }
                    *Pointer<uint8_t>(n5) = 32;
                    i++;
                }
                *Pointer<uint8_t>(n5) = 32;
                *Pointer<uint8_t>(n6) = 32;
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
        self->velocity = a1.bits;
    }

    // CWind::GetWind(float *): it calls sceVu0ScaleVector.
    DC_FUNCTION(0x13b4c0, "GetWind__5CWindFPf", void, CWind_GetWind, (Pointer<CWind> self, int a1))
    {
        sceVu0ScaleVector(a1, self.address + 16, asFloat(self->velocity));
    }

    // CWind::Step(): it calls rand.
    DC_FUNCTION(0x13b530, "Step__5CWindFv", void, CWind_Step, (Pointer<CWind> self))
    {
        Float f = Float(rand()) / 2.1474836e+09f - 0.5f;
        Float f2 = asFloat(self->gust) + asFloat(*Pointer<uint32_t>(0x2a188c)) * f;
        self->gust = f2.bits;
        if (f2 < 0.0f)
            self->gust = 0;
        if (asFloat(self->gust) <= 1.0f)
            return;
        self->gust = Float(1.0f).bits;
    }

    // CCloth::Draw(): it calls CFrameVu1::CFrameVu1, CFrameVu1::SetVisual, CFrameAttr::CFrameAttr, CFrame::SetAttr,
    // CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x13b640, "Draw__6CClothFv", void, CCloth_Draw, (int self))
    {
        Frame<0x300> frame;
        CFrameVu1_construct(frame + 0x20);
        CFrameVu1_SetVisual(frame + 0x20, self);
        Float f = Float(10000);
        int n = frame + 0x30;
        Member(CFrame, boxAX, uint32_t(n)) = f.bits;
        Member(CFrame, boxAY, frame + 0x34) = f.bits;
        Member(CFrame, boxAZ, frame + 0x38) = f.bits;
        Float f2 = Float(-10000);
        int n2 = frame + 0x40;
        Member(CFrame, boxBX, uint32_t(n2)) = f2.bits;
        Member(CFrame, boxBY, frame + 0x44) = f2.bits;
        Member(CFrame, boxBZ, frame + 0x48) = f2.bits;
        for (int i = 0; turn(i < 8); i++)
        {
            Member(ClothDrawFrame, corners[0], frame + 0x2f8) = n2;
            Member(ClothDrawFrame, corners[1], frame + 0x2fc) = n;
            Pointer<CFrame> frame2((i << 4) + (frame + 0));
            frame2->boxCorners[2].w = Float(1.0f).bits;
            frame2->boxCorners[2].x = Pointer<FVector>(Pointer<ClothDrawFrame>(frame + 0)->corners[i & 1])->x;
            frame2->boxCorners[2].y = Pointer<FVector>(Pointer<ClothDrawFrame>(frame + 0)->corners[(i & 2) != 0])->y;
            frame2->boxCorners[2].z = Pointer<FVector>(Pointer<ClothDrawFrame>(frame + 0)->corners[(i & 4) != 0])->z;
        }
        CFrameAttr_construct(frame + 0x290);
        Member(FrameAttributes, renderByte, frame + 0x29c) = 0;
        Member(FrameAttributes, renderBit, frame + 0x29b) = 0;
        Member(FrameAttributes, scissor, frame + 0x298) = 0;
        CFrame_SetAttr(frame + 0x20, frame + 0x290, 1, 0);
        CFrame_SetPosition2(frame + 0x20, 0.0f, 0.0f, 0.0f);
        MGDraw(frame + 0x20);
    }

    // CCloth::Clear(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x13b7a0, "Clear__6CClothFv", void, CCloth_Clear, (Pointer<CCloth> self))
    {
        Frame<0xa0> frame;
        int anchorFrame = self->anchorFrame;
        if (anchorFrame)
            CFrame_GetLWMatrix(anchorFrame, frame + 0x60);
        sceVu0ApplyMatrix(self.address + 240, frame + 0x60, self.address + 256);
        int i = 0;
        int n;
        int n2;
        for (;;)
        {
            if (i >= int(self->columns))
                return;
            loopTurned();
            for (int i2 = 0; turn(i2 < int(self->rows)); i2++)
            {
                n = self.address + (i2 << 8) + (i << 4);
                n2 = n + 4368;
                Pointer<FVector>(n + 16656)->x = 0;
                Member(FVector, y, uint32_t(n + 16660)) = 0;
                Member(FVector, z, uint32_t(n + 16664)) = 0;
                if (self->anchorFrame)
                {
                    sceVu0ApplyMatrix(n2, frame + 0x60, n + 272);
                    sceVu0CopyVector(n + 8464, n2);
                }
            }
            i++;
        }
    }

    // CCloth::Step(int): it calls CCloth::Clear, CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0SubVector, vuabs,
    // StretchBind2, sceVu0CopyVector, CBound::UpDate and others.
    DC_FUNCTION(0x13b8a0, "Step__6CClothFi", void, CCloth_Step, (Pointer<CCloth> self, int a1))
    {
        Frame<0x1d0> frame;
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        if (a1 < 0)
            CCloth_Clear(self);
        else
        {
            int n = 0;
            Float floorY = asFloat(self->floorY);
            int n2;
            int n3;
            for (int i = 0; turn(i < int(self->rows)); i++)
            {
                for (int i2 = 0; turn(i2 < int(self->columns)); i2++)
                {
                    n2 = i << 8;
                    n3 = i2 << 4;
                    *Pointer<Quad>(n2 + 0x70000000 + n3) = *Pointer<Quad>(self.address + n2 + n3 + 4368);
                }
            }
            int anchorFrame = self->anchorFrame;
            if (anchorFrame)
            {
                CFrame_GetLWMatrix(anchorFrame, frame + 0xc0);
                sceVu0ApplyMatrix(frame + 0xa0, frame + 0xc0, self.address + 256);
                sceVu0SubVector(frame + 0xb0, frame + 0xa0, self.address + 240);
                if (vuabs(frame + 0xb0) <= 10.0f && !self->followFull)
                {
                    Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) * asFloat(self->followX)).bits;
                    Member(FVector, y, frame + 0xb4) = (asFloat(Member(FVector, y, frame + 0xb4)) * asFloat(self->followY)).bits;
                    Member(FVector, z, frame + 0xb8) = (asFloat(Member(FVector, z, frame + 0xb8)) * asFloat(self->followZ)).bits;
                }
                else
                    n = 1;
                self->anchorX = Pointer<FVector>(frame + 0xa0)->x;
                self->anchorY = Member(FVector, y, frame + 0xa4);
                self->anchorZ = Member(FVector, z, frame + 0xa8);
            }
            int n4 = frame + 0xc0;
            loadVector(vf[1], uint32_t(n4));
            loadVector(vf[2], uint32_t(n4 + 16));
            loadVector(vf[3], uint32_t(n4 + 32));
            loadVector(vf[4], uint32_t(n4 + 48));
            loadVector(vf[5], uint32_t(self.address + 224));
            int n5;
            int n6;
            Pointer<FVector> fVector;
            int n7;
            Pointer<FVector> fVector2;
            for (int i3 = 0; turn(i3 < int(self->columns)); i3++)
            {
                for (int i4 = 0; turn(i4 < int(self->rows)); i4++)
                {
                    n5 = i4 << 8;
                    n6 = i3 << 4;
                    fVector = Pointer<FVector>(n5 + 0x70000000 + n6);
                    n7 = self.address + n5 + n6;
                    fVector2 = Pointer<FVector>(n7 + 16656);
                    if (n)
                    {
                        fVector->x = (asFloat(fVector->x) + asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                        fVector->y = (asFloat(fVector->y) + asFloat(Member(FVector, y, frame + 0xb4))).bits;
                        fVector->z = (asFloat(fVector->z) + asFloat(Member(FVector, z, frame + 0xb8))).bits;
                    }
                    else if (self->anchorFrame)
                    {
                        loadVector(vf[13], uint32_t(n7 + 272));
                        loadVector(vf[10], uint32_t(fVector.address));
                        loadVector(vf[11], uint32_t(fVector2.address));
                        loadVector(vf[12], frame + 0xb0);
                        vu0::mul(ctx, acc, vf[1], vu0::bc(vf[13], 0), 15);
                        vu0::madd(ctx, acc, acc, vf[2], vu0::bc(vf[13], 1), 15);
                        vu0::madd(ctx, acc, acc, vf[3], vu0::bc(vf[13], 2), 15);
                        vu0::madd(ctx, vf[23], acc, vf[4], vu0::bc(vf[13], 3), 15);
                        vu0::add(ctx, vf[10], vf[0], vu0::bc(vf[0], 0), 1);
                        vu0::add(ctx, vf[11], vf[0], vu0::bc(vf[0], 0), 1);
                        storeVector(vf[23], uint32_t(n7 + 30032));
                        vu0::sub(ctx, vf[20], vf[23], vf[10], 15);
                        vu0::mul(ctx, acc, vf[12], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, vf[26], acc, vf[20], vf[5], 15);
                        vu0::mul(ctx, acc, vf[10], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, acc, acc, vf[11], vu0::bc(vf[0], 3), 15);
                        vu0::madd(ctx, vf[10], acc, vf[26], vu0::bc(vf[0], 3), 14);
                        vu0::mul(ctx, acc, vf[0], vu0::bc(vf[0], 0), 15);
                        vu0::msub(ctx, vf[11], acc, vf[26], vu0::bc(vf[0], 3), 14);
                        storeVector(vf[10], uint32_t(fVector.address));
                        storeVector(vf[11], uint32_t(fVector2.address));
                    }
                    else
                    {
                        fVector->x = (asFloat(fVector->x) + asFloat(fVector2->x)).bits;
                        fVector->y = (asFloat(fVector->y) + asFloat(fVector2->y)).bits;
                        fVector->z = (asFloat(fVector->z) + asFloat(fVector2->z)).bits;
                    }
                }
            }
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2514c0);
            int n8 = ((self->columns << 4 >> 2) << 2) + 0x70001000;
            Member(FVector, y, frame + 0x104) = Float(0.5f).bits;
            Member(FVector, z, frame + 0x108) = Float(0.5f).bits;
            for (int i5 = 0; turn(i5 < int(self->columns - 1)); i5++)
            {
                Float f = asFloat(*Pointer<uint32_t>(0x2a186c)) + asFloat(*Pointer<uint32_t>(0x2a188c)) * (Float(i5) / Float(int(self->columns)));
                Pointer<FVector> fVector3((i5 << 4) + 0x70001000);
                fVector3->y = f.bits;
                fVector3->z = (1.0f - f).bits;
            }
            int i8;
            int n9;
            int n10;
            int n11;
            int n12;
            int n13;
            int n14;
            int n15;
            int n16;
            for (int i6 = 0; turn(i6 < 4 && !n); i6++)
            {
                for (int i7 = 0; turn(i7 < int(self->columns - 1)); i7++)
                {
                    for (i8 = 0; turn(i8 < int(self->rows)); i8++)
                    {
                        if (i8 >= 2)
                        {
                            n9 = i8 << 8;
                            n10 = i7 << 4;
                            Pointer<FVector>(frame + 0x100)->x = (2.0f * asFloat(*Pointer<uint32_t>(n10 + (n9 + self.address) + 12560))).bits;
                            StretchBind2(n9 + 0x70000000 + n10, ((i8 - 2) << 8) + 0x70000000 + n10, frame + 0x100);
                        }
                        else
                            Pointer<FVector>(frame + 0x100)->x = 0;
                        n11 = i8 << 8;
                        n12 = i7 << 4;
                        n13 = n12 + 0x70001000;
                        *Pointer<uint32_t>(n13) = *Pointer<uint32_t>(n12 + (n11 + self.address) + 12564);
                        n14 = n11 + 0x70000000;
                        StretchBind2(n14 + n12, n14 + ((i7 + 1) << 4), n13);
                    }
                }
                for (int i9 = 0; turn(i9 < int(self->rows)); i9++)
                {
                    if (!self->anchorFrame)
                    {
                        n15 = i9 << 8;
                        sceVu0CopyVector(n15 + 0x70000000, self.address + n15 + 272);
                    }
                    else
                    {
                        n16 = i9 << 8;
                        *Pointer<Quad>(n16 + 0x70000000) = *Pointer<Quad>(self.address + n16 + 30032);
                    }
                }
            }
            int bounds = self->bounds;
            if (bounds)
                CBound_UpDate(bounds);
            int bounds2;
            int n17;
            Float f2;
            Float f3;
            int n18;
            int n19;
            int n20;
            Pointer<FVector> fVector4;
            for (int i10 = 1; turn(i10 < int(self->columns)); i10++)
            {
                for (int i11 = 0; turn(i11 < int(self->rows)); i11++)
                {
                    bounds2 = self->bounds;
                    n17 = 0;
                    f2 = 0.0f;
                    Member(FVector, z, frame + 0x128) = 0;
                    Member(FVector, y, frame + 0x124) = 0;
                    Pointer<FVector>(frame + 0x120)->x = 0;
                    f3 = 0.0f;
                    while (turn(bounds2))
                    {
                        if (*Pointer<uint32_t>((i10 << 2) + ((i11 << 6) + self.address) + 29008) & (1 << (*Pointer<uint32_t>(bounds2 + 4) & 31)) && callAt<int>(*Pointer<uint32_t>(*Pointer<uint32_t>(bounds2 + 296) + 12), bounds2, int((i11 << 8) + 0x70000000 + (i10 << 4)), n8))
                        {
                            f2 += 1.0f;
                            n18 = frame + 0x120;
                            sceVu0AddVector(n18, n18, n8);
                            f3 += asFloat(*Pointer<uint32_t>(bounds2 + 48));
                            n17 = 1;
                        }
                        bounds2 = *Pointer<uint32_t>(bounds2);
                    }
                    if (n17)
                    {
                        n19 = i11 << 8;
                        n20 = i10 << 4;
                        fVector4 = Pointer<FVector>(n19 + 0x70000000 + n20);
                        fVector4->x = (asFloat(Pointer<FVector>(frame + 0x120)->x) / f2).bits;
                        fVector4->y = (asFloat(Member(FVector, y, frame + 0x124)) / f2).bits;
                        fVector4->z = (asFloat(Member(FVector, z, frame + 0x128)) / f2).bits;
                        Pointer<CCloth>(n20 + n19 + self.address)->links[0].points[0].w = (f3 / f2).bits;
                    }
                    else
                        Member(FVector, w, uint32_t((i10 << 4) + ((i11 << 8) + self.address) + 12572)) = Float(-1.0f).bits;
                }
            }
            *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x2514d0);
            int n22;
            int n23;
            Pointer<FVector> fVector5;
            Pointer<CCloth> cloth;
            Float sceVu0InnerProduct2;
            Float f4;
            int n24;
            Float w;
            int n25;
            int n26;
            Pointer<FVector> fVector6;
            Pointer<CCloth> cloth2;
            for (int i12 = 0; turn(i12 < int(self->rows)); i12++)
            {
                int wind = self->wind;
                if (wind)
                {
                    CWind_GetWindNoise(wind, frame + 0x130);
                    int n21 = frame + 0x130;
                    sceVu0ScaleVector(n21, n21, asFloat(self->windScale));
                }
                for (int i13 = 0; turn(i13 < int(self->columns)); i13++)
                {
                    n22 = i12 << 8;
                    n23 = i13 << 4;
                    fVector5 = Pointer<FVector>(n22 + 0x70000000 + n23);
                    cloth = Pointer<CCloth>(n23 + (n22 + self.address));
                    cloth->vel[0].points[0].x = (asFloat(cloth->vel[0].points[0].x) + (asFloat(self->forceX) + (asFloat(fVector5->x) - asFloat(cloth->prev[0].points[0].x)))).bits;
                    cloth->vel[0].points[0].y = (asFloat(cloth->vel[0].points[0].y) + (asFloat(self->forceY) + (asFloat(fVector5->y) - asFloat(cloth->prev[0].points[0].y)))).bits;
                    cloth->vel[0].points[0].z = (asFloat(cloth->vel[0].points[0].z) + (asFloat(self->forceZ) + (asFloat(fVector5->z) - asFloat(cloth->prev[0].points[0].z)))).bits;
                    sceVu0CopyVector(cloth.address + 8464, fVector5.address);
                    sceVu0Normalize(frame + 0x100, self.address + (i12 << 8) + (i13 << 4) + 16656);
                    sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x100, self.address + (i12 << 8) + (i13 << 4) + 20752);
                    if (sceVu0InnerProduct2 < 0.0f)
                        sceVu0InnerProduct2 *= -1.0f;
                    f4 = asFloat(*Pointer<uint32_t>(0x2a1890)) + (1.0f - sceVu0InnerProduct2);
                    if (f4 > 1.0f)
                        f4 = 1.0f;
                    n24 = (i13 << 4) + ((i12 << 8) + self.address);
                    Pointer<FVector>(n24 + 16656)->x = (asFloat(Pointer<FVector>(n24 + 16656)->x) + sceVu0InnerProduct2 * asFloat(Pointer<FVector>(frame + 0x130)->x)).bits;
                    Member(FVector, y, uint32_t(n24 + 16660)) = (asFloat(Member(FVector, y, uint32_t(n24 + 16660))) + sceVu0InnerProduct2 * asFloat(Member(FVector, y, frame + 0x134))).bits;
                    Member(FVector, z, uint32_t(n24 + 16664)) = (asFloat(Member(FVector, z, uint32_t(n24 + 16664))) + sceVu0InnerProduct2 * asFloat(Member(FVector, z, frame + 0x138))).bits;
                    Pointer<FVector>(n24 + 16656)->x = (asFloat(Pointer<FVector>(n24 + 16656)->x) * f4).bits;
                    Member(FVector, y, uint32_t(n24 + 16660)) = (asFloat(Member(FVector, y, uint32_t(n24 + 16660))) * f4).bits;
                    Member(FVector, z, uint32_t(n24 + 16664)) = (asFloat(Member(FVector, z, uint32_t(n24 + 16664))) * f4).bits;
                    if (n)
                    {
                        Pointer<FVector>(n24 + 16656)->x = 0;
                        Member(FVector, y, uint32_t(n24 + 16660)) = 0;
                        Member(FVector, z, uint32_t(n24 + 16664)) = 0;
                    }
                    else
                    {
                        w = asFloat(Member(FVector, w, uint32_t(n24 + 12572)));
                        if (w > 0.0f)
                        {
                            Pointer<FVector>(n24 + 16656)->x = (asFloat(Pointer<FVector>(n24 + 16656)->x) * w).bits;
                            Member(FVector, y, uint32_t(n24 + 16660)) = (asFloat(Member(FVector, y, uint32_t(n24 + 16660))) * asFloat(Member(FVector, w, uint32_t(n24 + 12572)))).bits;
                            Member(FVector, z, uint32_t(n24 + 16664)) = (asFloat(Member(FVector, z, uint32_t(n24 + 16664))) * asFloat(Member(FVector, w, uint32_t(n24 + 12572)))).bits;
                        }
                        n25 = i12 << 8;
                        n26 = i13 << 4;
                        fVector6 = Pointer<FVector>(n26 + (n25 + 0x70000000));
                        if (asFloat(fVector6->y) <= floorY && self->floorOn)
                        {
                            fVector6->y = floorY.bits;
                            cloth2 = Pointer<CCloth>(n26 + (n25 + self.address));
                            cloth2->vel[0].points[0].x = (asFloat(cloth2->vel[0].points[0].x) * asFloat(*Pointer<uint32_t>(0x2a1878))).bits;
                            cloth2->vel[0].points[0].z = (asFloat(cloth2->vel[0].points[0].z) * asFloat(*Pointer<uint32_t>(0x2a1878))).bits;
                        }
                    }
                }
            }
            Member(FVector, w, frame + 0x18c) = 0;
            Member(FVector, z, frame + 0x188) = 0;
            Member(FVector, y, frame + 0x184) = 0;
            Pointer<FVector>(frame + 0x180)->x = 0;
            int n27;
            int n28;
            int n29;
            int n30;
            int rows;
            int columns;
            int n31;
            int n32;
            int n33;
            int n34;
            int n35;
            int n36;
            int n37;
            for (int i14 = 0; turn(i14 < int(self->columns)); i14++)
            {
                for (int i15 = 0; turn(i15 < int(self->rows)); i15++)
                {
                    n27 = i15 + 1;
                    n28 = i15 - 1;
                    n29 = i14 - 1;
                    n30 = i14 + 1;
                    if (n28 < 0)
                        n28 = 0;
                    if (n29 < 0)
                        n29 = 0;
                    rows = self->rows;
                    if (n27 >= rows)
                        n27 = rows - 1;
                    columns = self->columns;
                    if (n30 >= columns)
                        n30 = columns - 1;
                    n31 = i14 << 4;
                    sceVu0SubVector(frame + 0x140, (n27 << 8) + 0x70000000 + n31, (i15 << 8) + 0x70000000 + n31);
                    n32 = i14 << 4;
                    sceVu0SubVector(frame + 0x150, (n28 << 8) + 0x70000000 + n32, (i15 << 8) + 0x70000000 + n32);
                    n33 = (i15 << 8) + 0x70000000;
                    sceVu0SubVector(frame + 0x160, n33 + (n29 << 4), n33 + (i14 << 4));
                    n34 = (i15 << 8) + 0x70000000;
                    sceVu0SubVector(frame + 0x170, n34 + (n30 << 4), n34 + (i14 << 4));
                    sceVu0OuterProduct(frame + 0x190, frame + 0x170, frame + 0x140);
                    sceVu0OuterProduct(frame + 0x1a0, frame + 0x150, frame + 0x170);
                    sceVu0OuterProduct(frame + 0x1b0, frame + 0x160, frame + 0x150);
                    sceVu0OuterProduct(frame + 0x1c0, frame + 0x140, frame + 0x160);
                    sceVu0AddVector(frame + 0x180, frame + 0x190, frame + 0x1a0);
                    n35 = frame + 0x180;
                    sceVu0AddVector(n35, n35, frame + 0x1b0);
                    n36 = frame + 0x180;
                    sceVu0AddVector(n36, n36, frame + 0x1c0);
                    n37 = frame + 0x180;
                    sceVu0ScaleVector(n37, n37, asFloat(self->normalScale));
                    sceVu0Normalize(self.address + (i15 << 8) + (i14 << 4) + 20752, frame + 0x180);
                }
            }
            int n38;
            int n39;
            for (int i16 = 0; turn(i16 < int(self->rows)); i16++)
            {
                for (int i17 = 0; turn(i17 < int(self->columns)); i17++)
                {
                    n38 = i16 << 8;
                    n39 = i17 << 4;
                    *Pointer<Quad>(self.address + n38 + n39 + 4368) = *Pointer<Quad>(n38 + 0x70000000 + n39);
                }
            }
        }
    }

    // CCloth::DrawVu1(sceVif1Packet *, float (*)[4], RenderInfo *, VU1_PROGRAM, i *, int): it calls
    // CCloth::CreateVUData, CVisualVu1::DrawVu1.
    DC_FUNCTION(0x13c530, "DrawVu1__6CClothFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii", int, CCloth_DrawVu12, (Pointer<CCloth> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        CCloth_CreateVUData(self, *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 36));
        self->vuData = *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 36);
        return CVisualVu1_DrawVu1(self, a1, a2, a3, a4, a5, a7, 0);
    }

    // CCloth::InitParam(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13c9b0, "InitParam__6CClothFv", void, CCloth_InitParam, (Pointer<CCloth> self))
    {
        Frame<0x60> frame;
        self->rows = 16;
        self->columns = 16;
        self->word34 = Float(1.0f).bits;
        self->word20 = 0;
        self->word28 = 0;
        self->word24 = 0;
        self->anchorFrame = 0;
        self->word40 = 0;
        self->word00 = 0;
        self->wind = 0;
        self->windScale = Float(1.0f).bits;
        self->floorY = 0;
        self->anchorX = 0;
        self->anchorY = 0;
        self->anchorZ = 0;
        self->pinPullX = *Pointer<uint32_t>(0x2a1870);
        self->pinPullY = *Pointer<uint32_t>(0x2a1870);
        self->pinPullZ = *Pointer<uint32_t>(0x2a1870);
        Float f = asFloat(*Pointer<uint32_t>(0x2a1874));
        self->followX = f.bits;
        self->followY = *Pointer<uint32_t>(0x2a1878);
        self->followZ = f.bits;
        self->forceX = 0;
        self->forceY = *Pointer<uint32_t>(0x2a187c);
        self->forceZ = 0;
        self->normalScale = Float(1.0f).bits;
        self->followFull = 0;
        self->floorOn = 1;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x251530);
        int i = 0;
        int n;
        for (;;)
        {
            if (i >= int(self->rows))
            {
                self->bounds = 0;
                self->byte94 = 0;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < int(self->columns)); i2++)
            {
                *Pointer<uint32_t>((i2 << 2) + ((i << 6) + self.address) + 29008) = 65535;
                n = self.address + (i << 8) + (i2 << 4);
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
        a2->x = (asFloat(a1->x) - asFloat(self->centerX)).bits;
        a2->y = (asFloat(a1->y) - asFloat(self->centerY)).bits;
        a2->z = (asFloat(a1->z) - asFloat(self->centerZ)).bits;
        a2->w = 0;
        sceVu0ApplyMatrix(a2.address, self.address + 128, a2.address);
        Float x = asFloat(a2->x);
        Float sizeX = asFloat(self->sizeX);
        if (x > sizeX)
            return 0;
        Float y = asFloat(a2->y);
        Float sizeY = asFloat(self->sizeY);
        if (y > sizeY)
            return 0;
        Float z = asFloat(a2->z);
        Float sizeZ = asFloat(self->sizeZ);
        if (z > sizeZ)
            return 0;
        if (x < -sizeX)
            return 0;
        if (y < -sizeY)
            return 0;
        if (z < -sizeZ)
            return 0;
        a2->x = (x * asFloat(self->invSizeX)).bits;
        a2->y = (asFloat(a2->y) * asFloat(self->invSizeY)).bits;
        a2->z = (asFloat(a2->z) * asFloat(self->invSizeZ)).bits;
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
            a2->x = (asFloat(a2->x) * asFloat(self->sizeX) / vuabs2).bits;
            a2->y = (asFloat(a2->y) * asFloat(self->sizeY) / vuabs2).bits;
            a2->z = (asFloat(a2->z) * asFloat(self->sizeZ) / vuabs2).bits;
        }
        a2->w = 0;
        sceVu0ApplyMatrix(a2.address, self.address + 64, a2.address);
        a2->x = (asFloat(a2->x) + asFloat(self->centerX)).bits;
        a2->y = (asFloat(a2->y) + asFloat(self->centerY)).bits;
        a2->z = (asFloat(a2->z) + asFloat(self->centerZ)).bits;
        a2->w = Float(1.0f).bits;
        return 1;
    }

    // CBound::SetDir(CFrame *, float *, float *, float *, float, float): it calls CBound::ChangeDir.
    DC_FUNCTION(0x13d4c0, "SetDir__6CBoundFP6CFramePfPfPfff", void, CBound_SetDir3, (Pointer<CBound> self, int a1, int a2, int a3, int a4, Float a5, Float a6))
    {
        self->attached = 1;
        self->frame = a1;
        self->frame2 = 0;
        CBound_ChangeDir(self, a2, a3, a4);
        Float sizeZ = asFloat(self->sizeZ);
        self->sizeX = a5.bits;
        self->sizeY = a6.bits;
        self->sizeZ = sizeZ.bits;
        if (asFloat(self->sizeX) > 0.0f)
            self->invSizeX = (1.0f / a5).bits;
        if (asFloat(self->sizeY) > 0.0f)
            self->invSizeY = (1.0f / a6).bits;
        if (asFloat(self->sizeZ) <= 0.0f)
            return;
        self->invSizeZ = (1.0f / sizeZ).bits;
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
        int frame2 = self->frame;
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, frame + 0x60);
            sceVu0ApplyMatrix(frame + 0x30, frame + 0x60, self.address + 240);
            sceVu0ApplyMatrix(frame + 0x40, frame + 0x60, self.address + 256);
            self->upW = 0;
            sceVu0ApplyMatrix(frame + 0x50, frame + 0x60, self.address + 272);
            sceVu0SubVector(frame + 0x20, frame + 0x30, frame + 0x40);
            self->centerX = ((asFloat(Pointer<FVector>(frame + 0x30)->x) + asFloat(Pointer<FVector>(frame + 0x40)->x)) / 2.0f).bits;
            self->centerY = ((asFloat(Member(FVector, y, frame + 0x34)) + asFloat(Member(FVector, y, frame + 0x44))) / 2.0f).bits;
            self->centerZ = ((asFloat(Member(FVector, z, frame + 0x38)) + asFloat(Member(FVector, z, frame + 0x48))) / 2.0f).bits;
        }
        else
        {
            sceVu0CopyVector(frame + 0x50, self.address + 272);
            sceVu0SubVector(frame + 0x20, self.address + 240, self.address + 256);
            self->centerX = ((asFloat(self->endAX) + asFloat(self->endBX)) / 2.0f).bits;
            self->centerY = ((asFloat(self->endAY) + asFloat(self->endBY)) / 2.0f).bits;
            self->centerZ = ((asFloat(self->endAZ) + asFloat(self->endBZ)) / 2.0f).bits;
        }
        CBound_SetDir2(self, frame + 0x20, frame + 0x50);
        Float sizeZ = asFloat(self->sizeZ);
        Float sizeY = asFloat(self->sizeY);
        Float sizeX = asFloat(self->sizeX);
        self->sizeX = sizeX.bits;
        self->sizeY = sizeY.bits;
        self->sizeZ = sizeZ.bits;
        if (asFloat(self->sizeX) > 0.0f)
            self->invSizeX = (1.0f / sizeX).bits;
        if (asFloat(self->sizeY) > 0.0f)
            self->invSizeY = (1.0f / sizeY).bits;
        if (asFloat(self->sizeZ) <= 0.0f)
            return;
        self->invSizeZ = (1.0f / sizeZ).bits;
    }

    // CBound::SetDir(float *): it calls sceVu0Normalize, vuabs, sceVu0UnitMatrix, sceVu0TransposeMatrix.
    DC_FUNCTION(0x13d8a0, "SetDir__6CBoundFPf", void, CBound_SetDir, (Pointer<CBound> self, int a1))
    {
        sceVu0Normalize(self.address + 208, a1);
        int n = self.address + 208;
        Float vuabs2 = vuabs(n);
        Float dirY = asFloat(self->dirY);
        self->dirY = 0;
        Float vuabs3 = vuabs(n);
        self->dirY = dirY.bits;
        Float f = 0.0f;
        Float f2;
        if (0.0f == vuabs3)
            f2 = 1.0f;
        else
        {
            f2 = asFloat(self->dirZ) / vuabs3;
            f = -asFloat(self->dirX) / vuabs3;
        }
        if (0.0f == vuabs2)
            vuabs2 = 1.0f;
        Float f3 = vuabs3 / vuabs2;
        Float f4 = asFloat(self->dirY) / vuabs2;
        sceVu0UnitMatrix(self.address + 128);
        self->m00 = f2.bits;
        self->m01 = (-f * f4).bits;
        self->m02 = (f * f3).bits;
        self->m03 = 0;
        self->m10 = 0;
        self->m11 = (-f3).bits;
        self->m12 = (-f4).bits;
        self->m13 = 0;
        self->m20 = f.bits;
        self->m21 = (f2 * f4).bits;
        self->m22 = (-f2 * f3).bits;
        self->m23 = 0;
        sceVu0TransposeMatrix(self.address + 64, self.address + 128);
    }

    // CBound::UpDateDirPos(): it calls CFrame::GetLWMatrix, sceVu0ApplyMatrix, sceVu0CopyVector, sceVu0SubVector,
    // sceVu0ScaleVector, sceVu0AddVector, CBound::SetDir.
    DC_FUNCTION(0x13d9f0, "UpDateDirPos__6CBoundFv", void, CBound_UpDateDirPos, (Pointer<CBound> self))
    {
        Frame<0xb0> frame;
        if (self->frame)
        {
            self->endAW = 0x3f800000;
            CFrame_GetLWMatrix(self->frame, frame + 0x20);
            sceVu0ApplyMatrix(frame + 0x60, frame + 0x20, self.address + 240);
        }
        else
            sceVu0CopyVector(frame + 0x60, self.address + 240);
        if (self->frame2)
        {
            self->endBW = 0x3f800000;
            CFrame_GetLWMatrix(self->frame2, frame + 0x20);
            sceVu0ApplyMatrix(frame + 0x70, frame + 0x20, self.address + 256);
        }
        else
            sceVu0CopyVector(frame + 0x70, self.address + 256);
        self->centerX = (0.5f * (asFloat(Pointer<FVector>(frame + 0x60)->x) + asFloat(Pointer<FVector>(frame + 0x70)->x))).bits;
        self->centerY = (0.5f * (asFloat(Member(FVector, y, frame + 0x64)) + asFloat(Member(FVector, y, frame + 0x74)))).bits;
        self->centerZ = (0.5f * (asFloat(Member(FVector, z, frame + 0x68)) + asFloat(Member(FVector, z, frame + 0x78)))).bits;
        sceVu0SubVector(frame + 0x80, frame + 0x70, frame + 0x60);
        sceVu0ScaleVector(frame + 0x90, frame + 0x80, 0.5f * (asFloat(self->stretchA) - 1.0f));
        sceVu0ScaleVector(frame + 0xa0, frame + 0x80, 0.5f * (asFloat(self->stretchB) - 1.0f));
        int n = frame + 0x70;
        sceVu0AddVector(n, n, frame + 0x90);
        int n2 = frame + 0x60;
        sceVu0SubVector(n2, n2, frame + 0xa0);
        sceVu0SubVector(frame + 0x80, frame + 0x70, frame + 0x60);
        Float sizeZ = asFloat(self->sizeZ);
        Float sizeY = asFloat(self->sizeY);
        Float sizeX = asFloat(self->sizeX);
        self->sizeX = sizeX.bits;
        self->sizeY = sizeY.bits;
        self->sizeZ = sizeZ.bits;
        if (asFloat(self->sizeX) > 0.0f)
            self->invSizeX = (1.0f / sizeX).bits;
        if (asFloat(self->sizeY) > 0.0f)
            self->invSizeY = (1.0f / sizeY).bits;
        if (asFloat(self->sizeZ) > 0.0f)
            self->invSizeZ = (1.0f / sizeZ).bits;
        CBound_SetDir(self, frame + 0x80);
    }

    // CBound::InitParam(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x13dcf0, "InitParam__6CBoundFv", void, CBound_InitParam, (Pointer<CBound> self))
    {
        self->centerX = 0;
        self->centerY = 0;
        self->centerZ = 0;
        self->centerW = 0x3f800000;
        self->word00 = 0;
        self->word04 = 0;
        self->word30 = Float(0.5f).bits;
        self->frame2 = 0;
        self->frame = 0;
        sceVu0CopyVector(self.address + 240, self.address + 192);
        sceVu0CopyVector(self.address + 256, self.address + 192);
        self->stretchB = Float(1.0f).bits;
        self->stretchA = Float(1.0f).bits;
    }

    // CBound::Sizeof(): a leaf (no calls).
    DC_FUNCTION(0x13de90, "Sizeof__6CBoundFv", int, CBound_Sizeof, (int self))
    {
        return 304;
    }

    // CMap::SetObject(int, CFrameVu1 *, int, int): it calls CObjectFrame::SetFrame.
    DC_FUNCTION(0x143870, "SetObject__4CMapFiP9CFrameVu1ii", int, CMap_SetObject2, (int self, int a1, int a2, int a3, int a4))
    {
        if (a1 >= 10 || a1 < 0)
            return 0;
        Pointer<CMap> map(a1 * 240 + self);
        map->objects[0].index = a4;
        map->objects[0].category = a3;
        int n = map.address + 384;
        CObjectFrame_SetFrame(n, a2, 0);
        return n;
    }

    // CMap::SetObject(CFrameVu1 *, int, int): it calls CMap::SetObject.
    DC_FUNCTION(0x1438f0, "SetObject__4CMapFP9CFrameVu1ii", int, CMap_SetObject, (Pointer<CMap> self, int a1, int a2, int a3))
    {
        int i;
        for (i = 0; turn(i < 10); i++)
        {
            if (int(self->objects[i].index) < 0)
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
    DC_FUNCTION(0x1439c0, "Draw__4CMapFv", void, CMap_Draw, (Pointer<CMap> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            Pointer<CMap> map(self.address + i * 240);
            Pointer<CMapObject> mapObject(map.address + 384);
            int category = map->objects[0].category;
            if (category >= 0)
            {
                Pointer<CategoryAttr> categoryAttr(self.address + category * 24);
                if (asFloat(categoryAttr->lodDistance0) > 0.0f && self->drawFlag)
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->drawLOD, int(mapObject.address), int(categoryAttr.address), int(categoryAttr->lodFirst), int(categoryAttr->lodLast), 0);
                else
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->draw, int(mapObject.address), int(categoryAttr.address));
            }
            i++;
        }
    }

    // CMap::Initialize(): it calls CMapObject::Initialize.
    DC_FUNCTION(0x143aa0, "Initialize__4CMapFv", void, CMap_Initialize, (Pointer<CMap> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            Pointer<CategoryAttr> categoryAttr(self.address + i * 24);
            categoryAttr->lodDistance0 = Float(-1.0f).bits;
            categoryAttr->lodFirst = 0;
            categoryAttr->lodLast = 3;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 10)
            {
                self->drawFlag = 1;
                return;
            }
            loopTurned();
            CMapObject_Initialize(self.address + i2 * 240 + 384);
            i2++;
        }
    }

    // CSound::GetSeInfTbl(): a leaf (no calls).
    DC_FUNCTION(0x143b60, "GetSeInfTbl__6CSoundFv", int, CSound_GetSeInfTbl, (int self))
    {
        return 0x1ce9f50;
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x15fd30, "SkipSpace__FR9input_str", int, SkipSpace3, (Pointer<InputText> a0))
    {
        int text = a0->text;
        int pos;
        for (pos = a0->pos; turn(pos < int(a0->size)); pos++)
        {
            if (CheckChar3(int8_t(*Pointer<uint8_t>(text + pos))))
                break;
        }
        a0->pos = pos;
        if (pos >= int(a0->size))
            return 0;
        return 1;
    }

    // PreProcess(input_str &): a leaf (no calls).
    DC_FUNCTION(0x15fe30, "PreProcess__FR9input_str", void, PreProcess2, (Pointer<InputText> a0))
    {
        int text, i, n, n2, n3, n4, n5, n6;
        text = a0->text;
        i = 0;
        for (;;)
        {
            if (i >= int(a0->size))
                return;
            loopTurned();
            n = text + i;
            if (*Pointer<uint8_t>(n) == 47 && *Pointer<uint8_t>(n + 1) == 47)
            {
                while (turn(i < int(a0->size)))
                {
                    n2 = text + i;
                    n3 = *Pointer<uint8_t>(n2);
                    if (n3 == 10 || n3 == 13)
                        break;
                    *Pointer<uint8_t>(n2) = 32;
                    i++;
                }
            }
            n4 = text + i;
            if (*Pointer<uint8_t>(n4) == 47 && *Pointer<uint8_t>(n4 + 1) == 42)
            {
                for (;;)
                {
                    if (i >= int(a0->size))
                        goto L1;
                    loopTurned();
                    n5 = text + i;
                    if (*Pointer<uint8_t>(n5) == 42)
                    {
                        n6 = n5 + 1;
                        if (*Pointer<uint8_t>(n5 + 1) == 47)
                            break;
                    }
                    *Pointer<uint8_t>(n5) = 32;
                    i++;
                }
                *Pointer<uint8_t>(n5) = 32;
                *Pointer<uint8_t>(n6) = 32;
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
        int n = self.address + seqNext * 80 + 4544;
        self->seqNext = seqNext + 1;
        if (int(self->seqNext) < 8)
            return n;
        self->seqNext = 0;
        return n;
    }

    // CNPCharacter::GetNowSeq(): a leaf (no calls).
    DC_FUNCTION(0x1564b0, "GetNowSeq__12CNPCharacterFv", int, CNPCharacter_GetNowSeq, (Pointer<CNPCharacter> self))
    {
        int seqNow = self->seqNow;
        return self.address + seqNow * 80 + 4544;
    }

    // CNPCharacter::NextSeq(): it calls CNPCharacter::GetNowSeq, CNPCharacter::CheckSeq.
    DC_FUNCTION(0x1564d0, "NextSeq__12CNPCharacterFv", void, CNPCharacter_NextSeq, (Pointer<CNPCharacter> self))
    {
        Pointer<NpcSeq>(CNPCharacter_GetNowSeq(self))->kind = 0;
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
        if (!self->on)
            return;
        if (!self->rootFrame)
            return;
        if (asFloat(self->fade) <= 0.0f)
            return;
        MGGetAmbient(frame + 0x20);
        sceVu0CopyVector(frame + 0x30, frame + 0x20);
        Pointer<FVector>(frame + 0x30)->x = (asFloat(Pointer<FVector>(frame + 0x30)->x) + asFloat(self->ambientR)).bits;
        Member(FVector, y, frame + 0x34) = (asFloat(Member(FVector, y, frame + 0x34)) + asFloat(self->ambientG)).bits;
        Member(FVector, z, frame + 0x38) = (asFloat(Member(FVector, z, frame + 0x38)) + asFloat(self->ambientB)).bits;
        Member(FVector, w, frame + 0x3c) = self->fade;
        MGSetAmbient(frame + 0x30);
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
            int frames = self->frames[i];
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
            Pointer<CFrame> frame3(CFrame_SearchFrame(shadowFrame, a1));
            if (frame3)
                frame3->attr.drawFlags = a2;
        }
        int shadeFrame = self->shadeFrame;
        if (shadeFrame)
        {
            Pointer<CFrame> frame4(CFrame_SearchFrame(shadeFrame, a1));
            if (frame4)
                frame4->attr.drawFlags = a2;
        }
        int collisionFrame = self->collisionFrame;
        if (collisionFrame)
        {
            Pointer<CFrame> frame5(CFrame_SearchFrame(collisionFrame, a1));
            if (frame5)
                frame5->collisionFlags = a2;
        }
        int collisionFrame2 = self->collisionFrame2;
        if (!collisionFrame2)
            return;
        Pointer<CFrame> frame6(CFrame_SearchFrame(collisionFrame2, a1));
        if (!frame6)
            return;
        frame6->collisionFlags = a2;
    }

    // CMapObject::Draw(): it calls CObjectFrame::Draw.
    DC_FUNCTION(0x1576c0, "Draw__10CMapObjectFv", void, CMapObject_Draw, (Pointer<CMapObject> self))
    {
        if (!self->shown)
            return;
        if (int(self->index) < 0)
            return;
        CObjectFrame_Draw(self);
    }

    // CMapObject::DrawLOD(float *, int, int, int *): it calls CObjectFrame::DrawLOD.
    DC_FUNCTION(0x157700, "DrawLOD__10CMapObjectFPfiiPi", void, CMapObject_DrawLOD, (Pointer<CMapObject> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x30> frame;
        if (!self->shown)
            return;
        if (int(self->index) < 0)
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
        int height = a3->height;
        int width = a3->width;
        int y = a3->y;
        Pointer<IntRect>(frame + 0x20)->x = a3->x;
        Member(IntRect, y, frame + 0x24) = y;
        Member(IntRect, w, frame + 0x28) = width;
        Member(IntRect, h, frame + 0x2c) = height;
        int height2 = a2->height;
        int width2 = a2->width;
        int y2 = a2->y;
        Pointer<IntRect>(frame + 0x10)->x = a2->x;
        Member(IntRect, y, frame + 0x14) = y2;
        Member(IntRect, w, frame + 0x18) = width2;
        Member(IntRect, h, frame + 0x1c) = height2;
        set2DSprite3(a0, a1, frame + 0x10, frame + 0x20, a4);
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
            if (!CScriptInterpreter_SearchCommand(self, self.address + 12))
                return -1;
            command = self->command;
            if (command < int(self->tagCount))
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
                printf(int(0x29a028));
                int command2 = self->command;
                int n3 = command2 * 5;
                printf(int(0x29a038), int(*Pointer<uint32_t>(self->tags + n3 * 20)));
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
        if (!memcmp(self->script + self->readPos, 2728000, 2))
        {
            n = 2;
            printf(int(0x29a048));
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
            if (int(self->scriptSize) < int(self->readPos))
                n3 = 0;
            if (!n3)
                return 0;
        } while (turn(n2 != 40));
        if (!CScriptInterpreter_CallFunction(self, frame + 0x3c))
            return 0;
        if (!*Pointer<uint32_t>(frame + 0x3c))
        {
            int n4;
            do
            {
                int readPos2 = self->readPos;
                n4 = *Pointer<uint8_t>(self->script + readPos2);
                self->readPos = readPos2 + 1;
                int n5 = 1;
                if (int(self->scriptSize) < int(self->readPos))
                    n5 = 0;
                if (!n5)
                    return 0;
            } while (turn(n4 != 125));
        }
        return n;
    }

    // CScriptInterpreter::CallFunction(int *): it calls SkipSpace, CheckChar, strcmp, strcpy, strlen, atoi, atof,
    // dptofp.
    DC_FUNCTION(0x15f470, "CallFunction__18CScriptInterpreterFPi", int, CScriptInterpreter_CallFunction, (Pointer<CScriptInterpreter> self, int a1))
    {
        Frame<0x2e0> frame;
        int i, i2, readPos, n, n2, n3, i3, n4, i4, i5;
        int i6, i7, i8, n5, n6, n7, n8;
        Pointer<ScriptCallFunctionFrame> scriptCallFunctionFrame;
        if (!SkipSpace3(self))
            return 0;
        i = 0;
        i2 = 0;
        for (;;)
        {
            readPos = self->readPos;
            n = *Pointer<uint8_t>(self->script + readPos);
            self->readPos = readPos + 1;
            n2 = 1;
            if (int(self->scriptSize) < int(self->readPos))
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
                    Pointer<ScriptCallFunctionFrame>(i + (frame + 0))->name[0] = n;
                    i++;
                    loopTurned();
                }
            }
            else
            {
                Pointer<ScriptCallFunctionFrame>(i + (frame + 0))->name[0] = 0;
                i++;
                i2++;
                loopTurned();
            }
        }
        scriptCallFunctionFrame = Pointer<ScriptCallFunctionFrame>(i + (frame + 0));
        scriptCallFunctionFrame->name[0] = 0;
        scriptCallFunctionFrame->name[1] = 0;
        if (!self->functions)
            return -1;
        n3 = 0;
        i3 = 0;
        for (;;)
        {
            if (i3 >= int(self->functionCount))
                goto L1;
            loopTurned();
            n4 = i3 * 104;
            if (!strcmp(*Pointer<uint32_t>(self->functions + n4), frame + 0x80))
                break;
            i3++;
        }
        n3 = self->functions + n4;
    L1:
        if (!n3)
            return -1;
        for (i4 = 0; turn(int(*Pointer<uint32_t>((i4 << 2) + n3 + 4)) >= 0); i4++)
        {
        }
        if (i4 != i2 || i2 >= 24)
            return -1;
        i5 = 0;
        i6 = self.address + self->bufferUsed + 24;
        i7 = frame + 0x80;
        i8 = 0;
        for (;;)
        {
            if (i8 >= i2)
            {
                *Pointer<uint32_t>(a1) = callAt<int>(*Pointer<uint32_t>(n3 + 100), int(frame + 0x280));
                return 1;
            }
            loopTurned();
            n5 = 0;
            do
            {
                n6 = i7;
                i7++;
            } while (turn(*Pointer<uint8_t>(n6)));
            n7 = i8 << 2;
            Pointer<ScriptCallFunctionFrame>(n7 + (frame + 0))->argPlaces[0] = i6;
            n8 = *Pointer<uint32_t>(n7 + n3 + 4);
            if (n8 != 2)
            {
                if (n8 != 1)
                {
                    if (!n8)
                    {
                        strcpy(i6, i7);
                        n5 = ((strlen(i7) >> 2) + 1) << 2;
                    }
                }
                else
                {
                    *Pointer<uint32_t>(i6) = atoi(i7);
                    n5 = 4;
                }
            }
            else
            {
                *Pointer<uint32_t>(i6) = dptofp(atof(i7)).bits;
                n5 = 4;
            }
            i6 += n5;
            i5 += n5;
            i8++;
        }
    }

    // CScriptInterpreter::GetArg(int *): it calls SkipSpace, CheckChar, strcpy, strlen, atoi, atof, dptofp.
    DC_FUNCTION(0x15f790, "GetArg__18CScriptInterpreterFPi", int, CScriptInterpreter_GetArg, (Pointer<CScriptInterpreter> self, int a1))
    {
        Frame<0x1a0> frame;
        if (!SkipSpace3(self))
            return 0;
        int i;
        for (i = 0; turn(int(*Pointer<uint32_t>(a1 + (i << 2))) >= 0); i++)
        {
        }
        int i2 = 0;
        int i3 = 0;
        int token;
        int n11;
        int token2;
        int n12;
        for (;;)
        {
            if (i3 >= i)
                return 1;
            loopTurned();
            int n = i3 << 2;
            int n2 = n + self.address;
            int n3 = n2 + 1060;
            *Pointer<uint32_t>(n2 + 1060) = self.address + i2 + 1156;
            int i4 = 0;
            if (!SkipSpace3(self))
                return 0;
            int readPos = self->readPos;
            int n4 = *Pointer<uint8_t>(self->script + readPos);
            self->readPos = readPos + 1;
            int n5 = 1;
            if (int(self->scriptSize) < int(self->readPos))
                n5 = 0;
            if (!n5)
                return 0;
            if (n4 != 44)
            {
                Member(ScriptGetArgFrame, token[0], frame + 0xa0) = n4;
                i4 = 1;
            }
            else if (!SkipSpace3(self))
                return 0;
            do
            {
                int readPos2 = self->readPos;
                int n6 = *Pointer<uint8_t>(self->script + readPos2);
                self->readPos = readPos2 + 1;
                int n7 = 1;
                if (int(self->scriptSize) < int(self->readPos))
                    n7 = 0;
                if (!n7)
                    return 0;
                if (n6 == 44 || !CheckChar3(int8_t(n6)))
                    break;
                Pointer<ScriptGetArgFrame>(i4 + (frame + 0))->token[0] = n6;
                i4++;
            } while (turn(true));
            Pointer<ScriptGetArgFrame>(i4 + (frame + 0))->token[0] = 0;
            int n8 = *Pointer<uint32_t>(a1 + n);
            if (n8 != 2)
            {
                int i5 = 1;
                if (n8 != 1)
                {
                    if (n8)
                        return -1;
                    if (int8_t(Member(ScriptGetArgFrame, token[0], frame + 0xa0)) != 34)
                        return -1;
                    int n9;
                    do
                    {
                        n9 = i5 + (frame + 0) + 160;
                        int n10 = int8_t(*Pointer<uint8_t>(n9));
                        if (n10 == 34)
                            break;
                        if (!n10)
                            return -1;
                        i5++;
                    } while (turn(true));
                    *Pointer<uint8_t>(n9) = 0;
                    strcpy(*Pointer<uint32_t>(n3), frame + 0xa1);
                    i2 += (((strlen(*Pointer<uint32_t>(n3)) + 1) >> 2) + 1) << 2;
                }
                else
                {
                    int i6 = 0;
                    for (;;)
                    {
                        token = int8_t(Pointer<ScriptGetArgFrame>(i6 + (frame + 0))->token[0]);
                        if (!token)
                            break;
                        loopTurned();
                        n11 = int8_t(token);
                        if ((n11 < 48 || n11 >= 58) && n11 != 45)
                            return -1;
                        i6++;
                    }
                    int atoi2 = atoi(frame + 0xa0);
                    *Pointer<uint32_t>(*Pointer<uint32_t>(n3)) = atoi2;
                    i2 += 4;
                }
            }
            else
            {
                int i7 = 0;
                for (;;)
                {
                    token2 = int8_t(Pointer<ScriptGetArgFrame>(i7 + (frame + 0))->token[0]);
                    if (!token2)
                        break;
                    loopTurned();
                    n12 = int8_t(token2);
                    if ((n12 < 48 || n12 >= 58) && n12 != 46 && n12 != 45)
                        return -1;
                    i7++;
                }
                Float dptofp2 = dptofp(atof(frame + 0xa0));
                *Pointer<uint32_t>(*Pointer<uint32_t>(n3)) = dptofp2.bits;
                i2 += 4;
            }
            i3++;
        }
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
            if (int(self->scriptSize) < int(self->readPos))
                n2 = 0;
            if (!n2)
                return 0;
            if (!CheckChar3(int8_t(n)))
                break;
            *Pointer<uint8_t>(i + (frame + 0) + 80) = n;
            i++;
        } while (turn(true));
        *Pointer<uint8_t>(i + (frame + 0) + 80) = 0;
        int n3 = int8_t(*Pointer<uint8_t>(frame + 0x50));
        if (n3 < 65 || n3 >= 91)
        {
            *Pointer<uint32_t>(a1) = -1;
            return 1;
        }
        for (int i2 = 0; turn(i2 < int(self->tagCount)); i2++)
        {
            int n4 = i2 * 5;
            if (!strcmp(*Pointer<uint32_t>(self->tags + n4 * 20), frame + 0x50))
            {
                *Pointer<uint32_t>(a1) = i2;
                return 1;
            }
        }
        if (!strcmp(frame + 0x50, 0x29a050))
            return 0;
        *Pointer<uint32_t>(a1) = -1;
        return 1;
    }

    // EdGetLYf(int): it calls check_key_mode, CGamePad::GetLYf.
    DC_FUNCTION(0x1698f0, "EdGetLYf__Fi", Float, EdGetLYf, (int a0))
    {
        if (check_key_mode(a0))
            return CGamePad_GetLYf(0x1cbc540);
        return Float(0.0f);
    }

    // EdPadOn(int, int): it calls check_key_mode, CGamePad::On.
    DC_FUNCTION(0x169940, "EdPadOn__Fii", int, EdPadOn, (int a0, int a1))
    {
        if (check_key_mode(a1))
            return CGamePad_On(0x1cbc540, a0);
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
        CCamera_GetRef(a0, frame + 0x40);
        *Pointer<uint32_t>(frame + 0x50) = (asFloat(*Pointer<uint32_t>(a2)) - asFloat(Pointer<FVector>(frame + 0x40)->x)).bits;
        int n = frame + 0x58;
        *Pointer<uint32_t>(n) = (asFloat(*Pointer<uint32_t>(a2 + 8)) - asFloat(Member(FVector, z, frame + 0x48))).bits;
        *Pointer<uint32_t>(frame + 0x54) = 0;
        Float distVector = DistVector(frame + 0x50);
        CCameraFollow_SetDistance(a0, asFloat(*Pointer<uint32_t>(0x2a1870)) + distVector);
        Float f = 0.0f;
        Float distance = CCameraFollow_GetDistance(a0);
        Float f2 = distance - asFloat(*Pointer<uint32_t>(0x2a1f18));
        if (f2 < 0.0f)
            f = -f2 / 10.0f;
        if (f2 > 0.0f)
            f = f2 / 15.0f;
        if (f > 2.0f)
            f = 2.0f;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2a1a20));
        if (f < f3)
            f = f3;
        if (f2 < 0.0f)
            f *= 2.0f;
        CCameraFollow_SetAngle(a0, atan2f(asFloat(*Pointer<uint32_t>(frame + 0x50)), asFloat(*Pointer<uint32_t>(n))));
        if (a3 < a4)
            CCameraFollow_AddAngle(a0, asFloat(*Pointer<uint32_t>(0x2a188c)) * -f);
        else
            CCameraFollow_AddAngle(a0, asFloat(*Pointer<uint32_t>(0x2a188c)) * f);
        Float distance2 = CCameraFollow_GetDistance(a0);
        if (distance2 < asFloat(*Pointer<uint32_t>(0x2a19f0)) * asFloat(*Pointer<uint32_t>(0x2a1f18)))
            CCameraFollow_AddHeight(a0, 1.0f);
    }

    // CDebugFont::Draw(): it calls CTextureManager::GetTexture, openGiftag, sceVif1PkAddGsAD, MGGetFBuffTex,
    // closeGiftag, set2DSprite.
    DC_ROUTINE(0x13df40, "Draw__10CDebugFontFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13dfa8: goto L13dfa8;
        case 0x13dff0: goto L13dff0;
        case 0x13e024: goto L13e024;
        case 0x13e038: goto L13e038;
        case 0x13e050: goto L13e050;
        case 0x13e090: goto L13e090;
        case 0x13e0c8: goto L13e0c8;
        case 0x13e130: goto L13e130;
        case 0x13e168: goto L13e168;
        case 0x13e184: goto L13e184;
        case 0x13e1b0: goto L13e1b0;
        case 0x13e1c8: goto L13e1c8;
        case 0x13e1f0: goto L13e1f0;
        case 0x13e218: goto L13e218;
        case 0x13e22c: goto L13e22c;
        case 0x13e240: goto L13e240;
        case 0x13e24c: goto L13e24c;
        case 0x13e298: goto L13e298;
        case 0x13e2b0: goto L13e2b0;
        case 0x13e2c8: goto L13e2c8;
        case 0x13e394: goto L13e394;
        case 0x13e3d8: goto L13e3d8;
        case 0x13e3f8: goto L13e3f8;
        case 0x13e40c: goto L13e40c;
        case 0x13e2d8: goto L13e2d8;
        case 0x13e438: goto L13e438;
        case 0x13e444: goto L13e444;
        case 0x13e48c: goto L13e48c;
        case 0x13e4a8: goto L13e4a8;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        word(call, call.sp() + 0xa0) = DC_FIELD(CDebugFont, x, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0xb0) = DC_FIELD(CDebugFont, y, call.ram, r[4].uw[0]);
        r[22].ud[0] = sx(DC_FIELD(CDebugFont, boxW, call.ram, r[4].uw[0]));
        r[16].ud[0] = sx(DC_FIELD(CDebugFont, boxH, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(r[21].uw[0] + 0x1c);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299068;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13dfa8)) // CTextureManager::GetTexture
            return;
    L13dfa8:
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13dfa8)) // the port's native site
            r[3].ud[0] = sx(call.sp() + 0x110);
        goto L13dfd8;
        r[2].ud[0] = half(call, call.sp() + 0x110);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(sd(((dword(call, call.sp() + 0x110) << 44) >> 58) << 32) >> 32);
        word(call, call.sp() + 0xd0) = r[2].uw[0];
    L13dfd8:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(DC_FIELD(CDebugFont, texName, call.ram, r[21].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13dff0)) // CTextureManager::GetTexture
            return;
    L13dff0:
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13dff0)) // the port's native site
            r[3].ud[0] = sx(call.sp() + 0x118);
        goto L13e240;
        r[2].ud[0] = half(call, call.sp() + 0x118);
        r[30].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = (dword(call, call.sp() + 0x118) << 44) >> 58;
        r[18].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x13dea0, 0x13e024)) // openGiftag
            return;
    L13e024:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x13e038)) // sceVif1PkAddGsAD
            return;
    L13e038:
        r[2].ud[0] = sx(call.sp() + 0x118);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 6;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e050)) // sceVif1PkAddGsAD
            return;
    L13e050:
        r[23].ud[0] = (r[18].ud[0] << 32) >> 32;
        r[3].ud[0] = ((sx(r[30].uw[0] >> 5) << 32) >> 32) | (r[23].ud[0] << 16);
        r[2].ud[0] = half(call, call.sp() + 0x11a);
        r[2].ud[0] = ((r[2].ud[0] << 54) >> 58) << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x13e090)) // sceVif1PkAddGsAD
            return;
    L13e090:
        r[4].ud[0] = byte(call, call.gpRelative(-0x73ff));
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
        byte(call, call.gpRelative(-0x73ff)) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint8_t>(DC_FIELD(CDebugFont, texAlpha, call.ram, r[21].uw[0]));
        byte(call, call.gpRelative(-0x7400)) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(call.gpRelative(-0x7400));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3b;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e0c8)) // sceVif1PkAddGsAD
            return;
    L13e0c8:
        r[2].ud[0] = sx(call.sp() + 0x120);
        dword(call, r[2].uw[0]) = dword(call, call.gpRelative(-0x7418));
        r[3].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x120);
        r[4].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[3].ud[0] = (r[3].ud[0] & r[5].ud[0]) | r[4].ud[0];
        DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x120) = static_cast<uint8_t>(r[3].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x122);
        r[3].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = (r[3].ud[0] & r[5].ud[0]) | r[4].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x2;
        r[3].ud[0] = (r[5].ud[0] & sx(0xfffffff9)) | r[4].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e130)) // sceVif1PkAddGsAD
            return;
    L13e130:
        r[6].ud[0] = sx(call.sp() + 0x128);
        dword(call, r[6].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[4].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x12c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x12c) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e168)) // sceVif1PkAddGsAD
            return;
    L13e168:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x13c) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x13e184)) // sceVif1PkAddGsAD
            return;
    L13e184:
        r[2].ud[0] = word(call, call.sp() + 0x13c);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8001;
        r[2].ud[0] = (r[2].ud[0] << 16) | 0x101;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x13e1b0)) // sceVif1PkAddGsAD
            return;
    L13e1b0:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        r[2].ud[0] = 0x79000000;
        r[6].ud[0] = r[2].ud[0] | 0x6c00;
        if (call.callGuest(8, 0x121028, 0x13e1c8)) // sceVif1PkAddGsAD
            return;
    L13e1c8:
        r[19].ud[0] = static_cast<uint64_t>(sd(sx((r[22].uw[0] << 4) + 0x6c00) << 32) >> 32);
        r[2].ud[0] = 0x79000000;
        r[6].ud[0] = r[19].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x13e1f0)) // sceVif1PkAddGsAD
            return;
    L13e1f0:
        r[2].ud[0] = static_cast<uint64_t>(sd(sx((r[16].uw[0] << 4) + 0x7900) << 32) >> 32);
        r[18].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[18].ud[0] | 0x6c00;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x13e218)) // sceVif1PkAddGsAD
            return;
    L13e218:
        r[6].ud[0] = r[19].ud[0] | r[18].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x13e22c)) // sceVif1PkAddGsAD
            return;
    L13e22c:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x13e240)) // sceVif1PkAddGsAD
            return;
    L13e240:
        r[4].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x12f130, 0x13e24c)) // MGGetFBuffTex
            return;
    L13e24c:
        goto L13e2c8;
        r[3].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5)) << 32) >> 32);
        r[3].ud[0] = r[3].ud[0] | (((dword(call, call.sp() + 0x130) << 44) >> 58) << 16);
        r[2].ud[0] = half(call, call.sp() + 0x132);
        r[2].ud[0] = ((r[2].ud[0] << 54) >> 58) << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x13e298)) // sceVif1PkAddGsAD
            return;
    L13e298:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e2b0)) // sceVif1PkAddGsAD
            return;
    L13e2b0:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x13e2c8)) // sceVif1PkAddGsAD
            return;
    L13e2c8:
        r[18] = {};
        r[19] = {};
        goto L13e414;
        for (;;)
        {
        L13e2d8:
            r[2].ud[0] = 0x20;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[18].ud[0] = sx(r[18].uw[0] + 0x8);
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            }
            else
            {
                r[2].ud[0] = 0xa;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x10);
                    r[18] = {};
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    goto L13e414;
                }
                if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13e314)) // the port's native site
                    r[2].ud[0] = byte(call, r[17].uw[0]);
                goto L13e40c;
                r[20].ud[0] = r[2].ud[0] & 0xf;
                if (sd(r[2].ud[0]) < 0)
                {
                    if (r[20].ud[0] != 0)
                    {
                        r[20].ud[0] = sx(r[20].uw[0] - 0x10);
                    }
                }
                word(call, call.sp() + 0xe0) = static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4);
                r[2].ud[0] = word(call, call.sp() + 0xc0);
                r[3] = r[2];
                r[4].ud[0] = 0x1000000;
                r[2].ud[0] = ((r[30].ud[0] << 32) >> 32) << 32;
                r[3].ud[0] = r[2].ud[0] | ((r[3].ud[0] | (((sx(word(call, call.sp() + 0xd0)) << 32) >> 32) << 16)) | r[4].ud[0]);
                r[3].ud[0] = (r[23].ud[0] << 48) | r[3].ud[0];
                r[2].ud[0] = r[4].ud[0] << 32;
                r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
                r[4].ud[0] = sx(gpWord(call, -0x742c));
                r[5].ud[0] = 0x50;
                if (call.callGuest(8, 0x121028, 0x13e394)) // sceVif1PkAddGsAD
                    return;
            L13e394:
                r[2].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0] << 32) >> 32) << 32;
                r[3].ud[0] = r[2].ud[0] | (sx(r[20].uw[0] << 3) | (sx(word(call, call.sp() + 0xe0) << 4) << 16));
                r[2].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 32) >> 32) << 48;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4].ud[0] = sx(gpWord(call, -0x742c));
                r[5].ud[0] = 0x51;
                if (call.callGuest(8, 0x121028, 0x13e3d8)) // sceVif1PkAddGsAD
                    return;
            L13e3d8:
                r[4].ud[0] = sx(gpWord(call, -0x742c));
                r[5].ud[0] = 0x52;
                r[2].ud[0] = 0x10;
                r[3].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = 8;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                if (call.callGuest(8, 0x121028, 0x13e3f8)) // sceVif1PkAddGsAD
                    return;
            L13e3f8:
                r[4].ud[0] = sx(gpWord(call, -0x742c));
                r[5].ud[0] = 0x53;
                r[6].ud[0] = 2;
                if (call.callGuest(8, 0x121028, 0x13e40c)) // sceVif1PkAddGsAD
                    return;
            L13e40c:
                r[18].ud[0] = sx(r[18].uw[0] + 0x8);
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            }
        L13e414:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13e2d8))
                return;
        }
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x13e420)) // the port's native site
            DC_FIELD(CDebugFont, textLen, call.ram, r[21].uw[0]) = 0;
        goto L13e444;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x13e438)) // sceVif1PkAddGsAD
            return;
    L13e438:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x13df00, 0x13e444)) // closeGiftag
            return;
    L13e444:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[22].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[16].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = word(call, call.sp() + 0xa0);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = word(call, call.sp() + 0xb0);
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[22].uw[0] - 0x1;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[16].uw[0] - 0x1;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(DC_FIELD(CDebugFont, texName, call.ram, r[21].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x13e48c)) // CTextureManager::GetTexture
            return;
    L13e48c:
        r[4].ud[0] = 0;
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x15c310, 0x13e4a8)) // set2DSprite
            return;
    L13e4a8:
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x13df40, 0x13dfa8, 0x13dff0, 0x13e024, 0x13e038, 0x13e050, 0x13e090, 0x13e0c8, 0x13e130, 0x13e168,
               0x13e184, 0x13e1b0, 0x13e1c8, 0x13e1f0, 0x13e218, 0x13e22c, 0x13e240, 0x13e24c, 0x13e298, 0x13e2b0,
               0x13e2c8, 0x13e394, 0x13e3d8, 0x13e3f8, 0x13e40c, 0x13e2d8, 0x13e438, 0x13e444, 0x13e48c, 0x13e4a8);

    // CreateCollisionMDT(unsigned int *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc64, memcpy,
    // CDataAlloc2_1_::Alloc, __nw, CCollision::CreateBBox, memset, VectorMaxMin, PlaneNormal.
    DC_FUNCTION(0x127250, "CreateCollisionMDT__FPUiP14CDataAlloc2<1>", int, CreateCollisionMDT, (int a0, int a1))
    {
        Pointer<MdtHeader> n1_Alloc64(CDataAlloc2_1_Alloc64(a1, (*Pointer<uint32_t>(a0 + 8) >> 4) + 1));
        memcpy(n1_Alloc64.address, a0, *Pointer<uint32_t>(a0 + 8));
        Pointer<CCollisionMDT> operator_new2(operator_new(64, CDataAlloc2_1_Alloc(a1, 4)));
        if (operator_new2)
        {
            Pointer<CCollision>(operator_new2.address)->vtable = 0x2a1100;
            Pointer<CCollision>(operator_new2.address)->vtable = 0x2a10d0;
            operator_new2->mdtData = 0;
            operator_new2->polyList = 0;
            operator_new2->polyCount = 0;
        }
        operator_new2->mdtData = n1_Alloc64.address;
        CCollision_CreateBBox(operator_new2);
        int n = n1_Alloc64.address + n1_Alloc64->vertexOffset;
        uint32_t n2 = n1_Alloc64.address + n1_Alloc64->recordTableOffset;
        int n3 = n1_Alloc64.address + n1_Alloc64->polygonOffset;
        uint32_t n4 = n3 + 16;
        int i = n4 + 8;
        int n5 = *Pointer<uint32_t>(n3 + 20);
        int n1_Alloc = CDataAlloc2_1_Alloc(a1, uint32_t(n5 * 112) >> 4);
        int i2 = 0;
        for (;;)
        {
            int n6 = *Pointer<uint32_t>(n4 + 4);
            if (uint32_t(i2) >= uint32_t(n6))
            {
                operator_new2->polyList = n1_Alloc;
                operator_new2->polyCount = n6;
                return operator_new2.address;
            }
            loopTurned();
            int n7 = n1_Alloc + i2 * 112;
            *Pointer<Quad>(n7) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i) << 4));
            int n8 = n7 + 16;
            *Pointer<Quad>(n7 + 16) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i + 4) << 4));
            int n9 = n7 + 32;
            *Pointer<Quad>(n7 + 32) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i + 8) << 4));
            int n10 = *Pointer<uint32_t>(i + 12);
            if (n1_Alloc64->recordTableOffset && n10 >= 0)
                *Pointer<Quad>(n7 + 64) = *Pointer<Quad>(n2 + (n10 << 4));
            else
                memset(n7 + 64, 0, 16);
            i += 20;
            VectorMaxMin2(n7 + 80, n7 + 96, n7, n8, n9);
            PlaneNormal(n7 + 48, n7, n8, n9);
            i2++;
        }
    }

    // CreateBBox(CBox3<f> *, float (*)[4], int): a leaf (no calls).
    DC_FUNCTION(0x1274e0, "CreateBBox__FP8CBox3<f>PA4_fi", void, CreateBBox, (Pointer<Box3> a0, Pointer<FVector> a1, int a2))
    {
        if (!a1)
        {
            a0->minX = 0;
            a0->maxX = 0;
            a0->minY = 0;
            a0->maxY = 0;
            a0->minZ = 0;
            a0->maxZ = 0;
            return;
        }
        a0->maxX = a1->x;
        a0->maxY = a1->y;
        a0->maxZ = a1->z;
        a0->minX = a1->x;
        a0->minY = a1->y;
        a0->minZ = a1->z;
        int i = 0;
        for (;;)
        {
            if (i >= a2)
                return;
            loopTurned();
            Float x = asFloat(a1->x);
            if (asFloat(a0->maxX) < x)
                a0->maxX = x.bits;
            Float y = asFloat(a1->y);
            if (asFloat(a0->maxY) < y)
                a0->maxY = y.bits;
            Float z = asFloat(a1->z);
            if (asFloat(a0->maxZ) < z)
                a0->maxZ = z.bits;
            Float x2 = asFloat(a1->x);
            if (asFloat(a0->minX) > x2)
                a0->minX = x2.bits;
            Float y2 = asFloat(a1->y);
            if (asFloat(a0->minY) > y2)
                a0->minY = y2.bits;
            Float z2 = asFloat(a1->z);
            if (asFloat(a0->minZ) > z2)
                a0->minZ = z2.bits;
            a1 = Pointer<FVector>(a1.address + 16);
            i++;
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
            callAt<void>(Pointer<CFrameVtbl>(operator_new2->vtable)->initialize, int(operator_new2.address), n1_Alloc);
            CFrameVu1_assign(operator_new2, a0);
            for (Pointer<CFrame> child(a0->frame.child); turn(child); child = Pointer<CFrame>(child->brother))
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
            callAt<void>(Pointer<CFrameVtbl>(operator_new2->vtable)->initialize, int(operator_new2.address), n1_Alloc);
            CFrame_assign(operator_new2, a0);
            for (Pointer<CFrame> child(a0->child); turn(child); child = Pointer<CFrame>(child->brother))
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
        printf(int(0x298dd0), used2, size);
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
        printf(int(0x298dd0), used2, size);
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
        printf(int(0x298dd0), used2, 1690000);
        do
        {
        } while (turn(true));
    }

    // CCloth::Initialize(CDataAlloc2<1> *): it calls CDataAlloc2_1_::Align64, CCloth::CreateVUData,
    // CDataAlloc2_1_::Alloc, CDataAlloc2_1_::Alloc64, sceVu0CopyVector, sceVu0AddVector, sceVu0SubVector, vuabs.
    DC_FUNCTION(0x13cbf0, "Initialize__6CClothFP14CDataAlloc2<1>", void, CCloth_Initialize, (Pointer<CCloth> self, int a1))
    {
        Frame<0xb0> frame;
        Pointer<CDataAlloc2> dataAlloc2(a1);
        if (!dataAlloc2)
            dataAlloc2 = Pointer<CDataAlloc2>(0x2ab010);
        CDataAlloc2_1_Align64(dataAlloc2);
        self->word24 = dataAlloc2->base + (dataAlloc2->used << 4);
        self->vuDataQwords = CCloth_CreateVUData(self, self->word24);
        CDataAlloc2_1_Alloc(dataAlloc2, self->vuDataQwords);
        self->word28 = CDataAlloc2_1_Alloc64(dataAlloc2, self->vuDataQwords);
        self->vuDataQwords = CCloth_CreateVUData(self, self->word28);
        int n;
        int n2;
        int n3;
        int n4;
        int n5;
        for (int i = 0; turn(i < int(self->rows)); i++)
        {
            *Pointer<uint32_t>((i << 2) + self.address + 28944) = 0;
            for (int i2 = 0; turn(i2 < int(self->columns)); i2++)
            {
                n = frame + 0x80;
                *Pointer<Quad>(n) = *Pointer<Quad>(0x251540);
                n2 = i2 << 8;
                n3 = i << 4;
                n4 = self.address + n2 + n3;
                sceVu0CopyVector(n4 + 8464, n);
                sceVu0CopyVector(n4 + 16656, frame + 0x80);
                sceVu0CopyVector(n4 + 20752, frame + 0x80);
                sceVu0CopyVector(n4 + 12560, frame + 0x80);
                n5 = n3 + (n2 + self.address);
                *Pointer<uint32_t>(n5 + 4380) = 0x3f800000;
                *Pointer<uint32_t>(n5 + 8476) = 0x3f800000;
            }
        }
        int n6;
        int n7;
        for (int i3 = 0; turn(i3 < int(self->columns)); i3++)
        {
            for (int i4 = 0; turn(i4 < int(self->rows)); i4++)
            {
                n6 = self.address + (i4 << 8) + (i3 << 4);
                n7 = n6 + 4368;
                sceVu0CopyVector(n6 + 8464, n7);
                sceVu0CopyVector(n6 + 272, n7);
            }
        }
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x251550);
        int i5 = 0;
        int rows;
        for (;;)
        {
            rows = self->rows;
            if (i5 >= rows)
                break;
            loopTurned();
            int n8 = frame + 0x90;
            sceVu0AddVector(n8, n8, self.address + (i5 << 4) + 272);
            i5++;
        }
        self->anchorLocalX = (asFloat(Pointer<FVector>(frame + 0x90)->x) / Float(rows)).bits;
        self->anchorLocalY = (asFloat(Member(FVector, y, frame + 0x94)) / Float(int(self->rows))).bits;
        self->anchorLocalZ = (asFloat(Member(FVector, z, frame + 0x98)) / Float(int(self->rows))).bits;
        self->anchorLocalW = 0x3f800000;
        int i6 = 0;
        int rows2;
        int n9;
        int n10;
        int n11;
        int n12;
        int n13;
        int n14;
        int n15;
        Float vuabs2;
        int n16;
        int n17;
        int n18;
        int n19;
        for (;;)
        {
            if (i6 >= int(self->columns))
                return;
            loopTurned();
            int i7 = 0;
            for (;;)
            {
                rows2 = self->rows;
                if (i7 >= rows2)
                    break;
                loopTurned();
                n9 = i7 + 1;
                n10 = i7 - 1;
                n11 = i6 - 1;
                n12 = i6 + 1;
                if (n10 > 0)
                {
                    n13 = i6 << 4;
                    sceVu0SubVector(frame + 0xa0, self.address + (i7 << 8) + n13 + 4368, self.address + (n10 << 8) + n13 + 4368);
                }
                else if (n9 >= rows2)
                {
                    n14 = i6 << 4;
                    sceVu0SubVector(frame + 0xa0, self.address + (i7 << 8) + n14 + 4368, self.address + (n10 << 8) + n14 + 4368);
                }
                else
                {
                    n15 = i6 << 4;
                    sceVu0SubVector(frame + 0xa0, self.address + (i7 << 8) + n15 + 4368, self.address + (n9 << 8) + n15 + 4368);
                }
                vuabs2 = vuabs(frame + 0xa0);
                n16 = i7 << 8;
                n17 = n16 + self.address;
                n18 = i6 << 4;
                n19 = n18 + n17;
                Pointer<FVector>(n19 + 12560)->x = vuabs2.bits;
                if (n12 >= int(self->columns))
                    sceVu0SubVector(frame + 0xa0, n19 + 4368, n17 + (n11 << 4) + 4368);
                else
                    sceVu0SubVector(frame + 0xa0, n19 + 4368, n17 + (n12 << 4) + 4368);
                *Pointer<uint32_t>(n18 + (n16 + self.address) + 12564) = vuabs(frame + 0xa0).bits;
                i7++;
            }
            i6++;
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
        int columns;
        uint32_t n9;
        int n10;
        int n11;
        int i3;
        int n12;
        int n13;
        int n14;
        int i4;
        int i5;
        for (;;)
        {
            if (i >= int(self->rows))
            {
                callAt<void>(Pointer<CClothVtbl>(self->vtable)->initializeAlloc, int(self.address), n);
                return;
            }
            loopTurned();
            int i2 = 0;
            for (;;)
            {
                columns = self->columns;
                if (i2 >= columns)
                    break;
                loopTurned();
                n9 = i2 + i * columns;
                n10 = self.address + (i << 8) + (i2 << 4);
                sceVu0CopyVector(n10 + 4368, n2 + (n9 << 4));
                n11 = n6;
                for (i3 = 0; turn(i3 < int(n7)); i3++)
                {
                    n12 = *Pointer<uint32_t>(n11 + 4);
                    n13 = *Pointer<uint32_t>(n11 + 8);
                    memcpy(self.address + 96, n4 + n13 * 96, 96);
                    n14 = n11 + 12;
                    i4 = n14;
                    for (i5 = 0; turn(i5 < n12); i5++)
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
        printf(int(0x2996b0), used, 6000);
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
        printf(int(0x2996b0), used2, 6000);
        do
        {
        } while (turn(true));
    }

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it calls
    // set3DSprite.
    DC_FUNCTION(0x15d470, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", void, set3DSprite2, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x20> frame;
        int n = frame + 0x1c;
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a1eec);
        Member(SpriteRgba, alpha, frame + 0x1f) = a7;
        set3DSprite3(a0, a1, a2, a3, a4, a5, a6, n);
    }

    // CWind::CWind(): it calls rand.
    DC_FUNCTION(0x13b5e0, "__ct__5CWindFv", void, CWind_construct, (Pointer<CWind> self))
    {
        self->velocity = 0;
        self->gust = (Float(rand()) / 2.1474836e+09f).bits;
    }

    // CCloth::CCloth(int, int, float): it calls CVisualVu1::CVisualVu1, CCloth::InitParam.
    DC_FUNCTION(0x13cb70, "__ct__6CClothFiif", int, CCloth_construct, (Pointer<CCloth> self, int a1, int a2, Float a3))
    {
        CVisualVu1_construct(self);
        self->vtable = 0x2a1390;
        CCloth_InitParam(self);
        self->rows = a1;
        self->columns = a2;
        self->word34 = a3.bits;
        return self.address;
    }

    // CBound::CBound(float, float, float): it calls CBound::InitParam, CBound::SetDir.
    DC_FUNCTION(0x13dd70, "__ct__6CBoundFfff", int, CBound_construct, (Pointer<CBound> self, Float a1, Float a2, Float a3))
    {
        Frame<0x40> frame;
        self->vtable = 0x2a1380;
        CBound_InitParam(self);
        self->sizeX = a1.bits;
        self->sizeY = a2.bits;
        self->sizeZ = a3.bits;
        if (asFloat(self->sizeX) > 0.0f)
            self->invSizeX = (1.0f / a1).bits;
        if (asFloat(self->sizeY) > 0.0f)
            self->invSizeY = (1.0f / a2).bits;
        if (asFloat(self->sizeZ) > 0.0f)
            self->invSizeZ = (1.0f / a3).bits;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x251570);
        CBound_SetDir(self, n);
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
        self->vtable = 0x2a1720;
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
        CCloth_CreateVUData(self, *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 36));
        self->vuData = *Pointer<uint32_t>((*Pointer<uint32_t>(0x2a23b0) << 2) + self.address + 36);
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
        int n = frame + 0x90;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x251520);
        Float f = asFloat(*Pointer<uint32_t>(0x2a186c));
        *Pointer<uint32_t>(frame + 0xb0) = f.bits;
        *Pointer<uint32_t>(frame + 0xb4) = f.bits;
        *Pointer<uint32_t>(frame + 0xb8) = f.bits;
        *Pointer<uint32_t>(frame + 0xbc) = 0;
        int n2 = frame + 0xa0;
        *Pointer<Quad>(n2) = *Pointer<Quad>(n);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(n);
        int n3 = 0;
        int setMaterial = SetMaterial(a1, n2);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, self.address + 148, -1));
        int n4;
        if (texture2)
            n4 = setMaterial + SetTEX0(a1 + (setMaterial << 2), texture2->tex0, texture2->tex1);
        else
            n4 = setMaterial + SetTEX0(a1 + (setMaterial << 2), 0, 0);
        int n11;
        int n12;
        int n13;
        int n14;
        int n15;
        int n16;
        for (int i = 0; turn(i < int(self->rows - 1)); i++)
        {
            int columns = self->columns;
            int n5 = columns << 1;
            *Pointer<Quad>(a1 + (n4 << 2)) = *Pointer<Quad>(frame + 0x80);
            int n6 = n4 + 3;
            int n7 = a1 + ((n4 + 4) << 2);
            *Pointer<uint32_t>(n7) = n5 | 32768;
            *Pointer<uint32_t>(n7 + 4) = 0x302e4000;
            *Pointer<uint32_t>(n7 + 8) = 1042;
            *Pointer<uint32_t>(n7 + 12) = 0;
            int n8 = a1 + ((n4 + 8) << 2);
            *Pointer<uint32_t>(n8) = n5;
            *Pointer<uint32_t>(n8 + 4) = 4;
            *Pointer<uint32_t>(n8 + 8) = 0;
            *Pointer<uint32_t>(n8 + 12) = 0;
            int n9 = n4 + 12;
            int i2 = a1 + (n9 << 2);
            int n10 = columns << 5;
            int i3 = i2 + n10;
            int i4 = i3 + n10;
            if (*Pointer<uint32_t>((i << 2) + self.address + 28944))
            {
                for (int i5 = 0; turn(i5 < n5 >> 1); i5++)
                {
                    n11 = i5 << 4;
                    n12 = self.address + ((i + 1) << 8) + n11;
                    *Pointer<Quad>(i2) = *Pointer<Quad>(n12 + 4368);
                    *Pointer<Quad>(i3) = *Pointer<Quad>(n12 + 20752);
                    *Pointer<Quad>(i4) = *Pointer<Quad>(n12 + 24848);
                    n13 = self.address + (i << 8) + n11;
                    *Pointer<Quad>(i2 + 16) = *Pointer<Quad>(n13 + 4368);
                    i2 += 32;
                    *Pointer<Quad>(i3 + 16) = *Pointer<Quad>(n13 + 20752);
                    i3 += 32;
                    *Pointer<Quad>(i4 + 16) = *Pointer<Quad>(n13 + 24848);
                    i4 += 32;
                }
            }
            else
            {
                for (int i6 = 0; turn(i6 < n5 >> 1); i6++)
                {
                    n14 = i6 << 4;
                    n15 = self.address + (i << 8) + n14;
                    *Pointer<Quad>(i2) = *Pointer<Quad>(n15 + 4368);
                    *Pointer<Quad>(i3) = *Pointer<Quad>(n15 + 20752);
                    *Pointer<Quad>(i4) = *Pointer<Quad>(n15 + 24848);
                    n16 = self.address + ((i + 1) << 8) + n14;
                    *Pointer<Quad>(i2 + 16) = *Pointer<Quad>(n16 + 4368);
                    i2 += 32;
                    *Pointer<Quad>(i3 + 16) = *Pointer<Quad>(n16 + 20752);
                    i3 += 32;
                    *Pointer<Quad>(i4 + 16) = *Pointer<Quad>(n16 + 24848);
                    i4 += 32;
                }
            }
            int n17 = n5 * 3;
            int n18 = n9 + (n17 << 2);
            int n19 = a1 + (n6 << 2);
            *Pointer<uint32_t>(n19) |= (n17 + 2) << 16;
            if (!n3)
            {
                *Pointer<Quad>(a1 + (n18 << 2)) = *Pointer<Quad>(frame + 0x60);
                n3 = 1;
            }
            else
                *Pointer<Quad>(a1 + (n18 << 2)) = *Pointer<Quad>(frame + 0x70);
            n4 = n18 + 4;
        }
        *Pointer<Quad>(a1 + (n4 << 2)) = *Pointer<Quad>(frame + 0x50);
        int n20 = n4 + 4;
        int n21 = n20 & 3;
        if (n20 >= 0)
            return ((n4 + 4) >> 2) + (n21 != 0);
        if (n21)
            return ((n4 + 4) >> 2) + (n21 - 4 != 0);
        return ((n4 + 4) >> 2) + (n21 != 0);
    }
    DC_REPLACED(0x13c5f0);

    // openGiftag(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag.
    DC_FUNCTION(0x13dea0, "openGiftag__FP13sceVif1Packet", void, openGiftag, (int a0))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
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
