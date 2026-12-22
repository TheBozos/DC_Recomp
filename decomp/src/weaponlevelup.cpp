// The weapon level-up's frame (CWeaponLevelUp::Step): the effect shown when a weapon levels up, breaks, builds up, is
// recovered or cured, run by its state (this + 0x1314) through a jump table (0x29F500, 32 states). The music volume it
// lowers the jingle's sound to is native (world.h: menuBgmVolume, BattleMenuInit's); the object itself stays in guest
// RAM (its kind at + 0x1302, texture block at + 0x1304, the motion's model at + 0x120 with its virtual table at +
// 0x1C0, the weapon at + 0x12D4, the timer at + 0x1310).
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

    // void CWeaponLevelUp::Step(): nothing for no kind (+ 0x1302 of -1); the motion's state (+ 0xD90, when a model is
    // set at + 0x1DC; 3: done). By state: 1 loads: the effect's background read (ReadBG, ReadBGSync) and the sound's
    // sync counted, the jingle (SetSnd with the music volume, a quarter, 7) unless the kind is 3 to 6 or 9; once both
    // are done, the kind's effect files (".img" and ".cfg" names from 0x295940 and 0x295920 by the kind's index in
    // 0x295908) read from the first background read, the texture block reloaded with the image, the model built after
    // the read (MenuCalcBufAlignment; 0x1DAA8D0's buffer of 0x9100 bytes; the model's virtual 0xC4 and 0xB4), its
    // place (0x295980's, or the object's + 0x1308 / + 0x130C for kinds 4 and 9), scale (1 or 2 for kinds 1 and 2, gp
    // - 0x7CEC's or 2.0) and motion (the level at + 0x12DC, 6, -1.0) set, the kind's sound (0x14 for 7, 8, 10 to 13;
    // 0x1C for 2, 0x15 when the weapon is the last; 0x19 for 0; 0x1A for 1), the four sound slots at 0x1DA2270 (and
    // the ten at 0x1DA22E0) cleared; then the next state. The other states wait on the motion: 2 counts to 140 then
    // jumps to 3; 3 and 5 count and on the motion's end stop (+ 0x1300 0) with the timer at 200 or 12; 4 counts and,
    // on the end, raises the level, restarts the motion and either clears the weapon (a default weapon's level back
    // to 0) or copies it from the list (WepDataListToHaveCopy); 6 raises the level, rebuilds the weapon
    // (SetWeaponBuildValue, its options, menuWeaponModelRead cleared), restarts the motion; 9 plays a sound while the
    // character's value (+ 0x410) is between 52 and gp - 0x7FC8's, then on the end stops, or goes on (Initialize)
    // while + 0x12E2 is under 400; 7, 8 and 11 stop on the end.
    DC_FUNCTION(0x237010, "Step__14CWeaponLevelUpFv", void, CWeaponLevelUp_Step, (Pointer<CWeaponLevelUp> self))
    {
        Frame<0x150> frame;
        Pointer<WeaponLevelUpStepFrame> weaponLevelUpStepFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x50);
        Pointer<uint8_t> bytes2(frame + 0xe0);
        Pointer<char> text(frame + 0x100);
        Pointer<uint32_t> values2(frame + 0x120);
        Pointer<int> value(frame + 0x14c);
        World &w = world();
        // The model (this + 0x120)'s virtual call at slot.
        // The timer (+ 0x1310) counted on by 1.0.
        // The motion restarted: the level (+ 0x12DC), 6, -1.0.
        // The next state.
        if (self->kind == -1)
            return;
        int motionState = 0;
        if (self->model.rootFrame)
            motionState = self->model.motionState;
        int scene = self->scene;
        if (uint32_t(scene) >= 32)
            return;
        jumpTable();
        switch (scene)
        {
        case 0:
            return;
        case 1:
        case 4:
        case 7:
        case 10:
        case 12:
        case 14:
        case 16:
        case 18:
        case 20:
        case 22:
        case 24:
        case 26:
        case 28:
        case 30:
        {
            ReadBG();
            int i = 0;
            if (!ReadBGSync())
                i = 1;
            if (!SndSPSeSyncBG())
            {
                i++;
                int kind = self->kind;
                if (kind != 6 && kind != 3 && kind != 9 && kind != 4 && kind != 5)
                {
                    int menuBgmVolume = w.menuBgmVolume;
                    CWeaponLevelUp_SetSnd(self, menuBgmVolume, menuBgmVolume >> 2, 7);
                }
            }
            if (i < 2)
                return;
            copyBlock(values, 0x2958e0, 36, 16);
            values[1] = self->textureGroup;
            values[4] = self->textureGroup;
            Float f2 = asFloat(*Pointer<uint32_t>(0x295910));
            int n = int16_t(*Pointer<uint16_t>(0x295914));
            copyBytes(AddressOf(weaponLevelUpStepFrame, fileIndex[0]), 0x295908, 8);
            *Pointer<uint32_t>(int(AddressOf(weaponLevelUpStepFrame, fileIndex[8]).address)) = f2.bits;
            *Pointer<uint16_t>(int(AddressOf(weaponLevelUpStepFrame, fileIndex[12]).address)) = n;
            Float f3 = asFloat(*Pointer<uint32_t>(0x295930));
            copyBytes(AddressOf(weaponLevelUpStepFrame, cfgNames[0]), 0x295920, 16);
            weaponLevelUpStepFrame->cfgNames[4] = f3.bits;
            copyBlock(AddressOf(weaponLevelUpStepFrame, imgNames[0]), 0x295940, 56, 16);
            int n2 = *Pointer<int8_t>(self->kind + bytes.address + 304) << 2;
            strcpy(bytes2, Pointer<WeaponLevelUpStepFrame>(n2 + bytes.address)->imgNames[0]);
            strcpy(text, Pointer<WeaponLevelUpStepFrame>(n2 + bytes.address)->cfgNames[0]);
            strcat(text, 0x29f4a0 /* ".img" */);
            strcat(bytes2, 0x29f4a8 /* ".cfg" */);
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            values[3] = GetPackFile2(readBGFile->data, text, value);
            CTextureManager_DeleteTextureBlock(TexManager, self->textureGroup);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
            int data = readBGFile->data;
            int menuCalcBufAlignment = MenuCalcBufAlignment(data + ((readBGFile->size >> 4) << 4) + 16);
            callAt<void>(self->model.vtable->initialize, AddressOf(self, model));
            menuEffectCashBuffer().base = menuCalcBufAlignment;
            menuEffectCashBuffer().size = 37120;
            menuEffectCashBuffer().used = 0;
            callAt<void>(self->model.vtable->loadPackData, AddressOf(self, model), data, bytes2, MenuEffectCashBuffer, MenuEffectCashBuffer);
            self->loadBuffer = menuEffectCashBuffer().base + (menuEffectCashBuffer().used << 4);
            self->scene = self->scene + 1;
            self->timer = 0.0f;
            self->busy = 1;
            copyBytes(values2, 0x295980, 16);
            int n3 = self->kind - 4;
            if (uint32_t(n3) < 10)
            {
                jumpTable();
                switch (n3)
                {
                case 3:
                    break;
                default:
                    values2[0] = self->cureX.bits;
                    values2[1] = self->cureY.bits;
                    break;
                }
            }
            callAt<void>(self->model.vtable->setPositionPtr, AddressOf(self, model), values2);
            copyBytes(AddressOf(weaponLevelUpStepFrame, scale[0]), 0x295990, 12);
            int kind = self->kind;
            if (kind == 2)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                    weaponLevelUpStepFrame->scale[i2] = 2.0f;
            }
            else if (kind == 1)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                    weaponLevelUpStepFrame->scale[i2] = 1.38f;
            }
            callAt<void>(self->model.vtable->setScalePtr, AddressOf(self, model), frame + 0x140);
            self->model.motionNo = self->motionNo;
            self->model.motionFlags = 6;
            self->model.motionOverride = -1.0f;
            callAt<void>(self->model.vtable->step, AddressOf(self, model));
            int n4 = -1;
            int kind2 = self->kind;
            if (kind2 != 10 && kind2 != 7 && kind2 != 8 && kind2 != 13 && kind2 != 12 && kind2 != 11)
            {
                if (kind2 == 2)
                {
                    n4 = 28;
                    if (IsLastWeapon(self->weaponIndex))
                        n4 = 21;
                }
                else if (!kind2)
                    n4 = 25;
                else if (kind2 == 1)
                    n4 = 26;
            }
            else
                n4 = 20;
            if (n4 >= 0)
                SndSPSePlay(n4, -1);
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                CommonMenuMes1->textVars[i2] = -1;
                if (i2 >= 0 && i2 < 10)
                {
                    CommonMenuMes1->lines[i2].x = -1;
                    CommonMenuMes1->lines[i2].y = -1;
                }
            }
            return;
        }
        case 2:
        {
            Float f2 = self->timer + 1.0f;
            self->timer = f2;
            if (f2 < 140.0f)
                return;
            self->scene = 3;
            return;
        }
        case 3:
            self->timer += 1.0f;
            if (motionState != 3)
                return;
            self->timer = 200.0f;
            self->busy = 0;
            return;
        case 5:
        {
            self->timer += 1.0f;
            if (motionState != 3)
                return;
            self->motionNo = self->motionNo + 1;
            self->model.motionNo = self->motionNo;
            self->model.motionFlags = 6;
            self->model.motionOverride = -1.0f;
            self->scene = self->scene + 1;
            self->timer = 0.0f;
            int n = 1;
            if (IsDefaultWeapon(self->weaponHave->weaponId) >= 0)
            {
                n = 0;
                self->weaponHave->level = 0;
                self->byte12E1 = 1;
            }
            if (!n)
            {
                Pointer<WeaponHave> weaponHave = self->weaponHave;
                WepDataListToHaveCopy(weaponHave->weaponId, weaponHave);
                return;
            }
            memset(self->weaponHave, 0, 248);
            self->weaponHave->weaponId = -1;
            return;
        }
        case 6:
            self->timer += 1.0f;
            if (motionState != 3)
                return;
            self->timer = 12.0f;
            self->busy = 0;
            return;
        case 8:
        {
            if (motionState != 3)
                return;
            self->motionNo = self->motionNo + 1;
            SetWeaponBuildValue(self->weaponHave, self->weaponIndex);
            self->weaponHave->weaponId = uint16_t(self->weaponIndex);
            self->weaponHave->level = 0;
            self->weaponHave->abs = 0;
            int defaultWeaponOptionSet = DefaultWeaponOptionSet(self->weaponIndex);
            if (defaultWeaponOptionSet != 1)
            {
                int weaponOptionStatus = CheckWeaponOptionStatus(defaultWeaponOptionSet);
                Pointer<WeaponHave> weaponHave = self->weaponHave;
                weaponHave->statusFlags = weaponHave->statusFlags | weaponOptionStatus;
            }
            w.menuWeaponModelRead = 0;
            self->byte12E0 = 1;
            self->model.motionNo = self->motionNo;
            self->model.motionFlags = 6;
            self->model.motionOverride = -1.0f;
            printf(0x29f4b0 /* "effect setmotion tuuka \n" */);
            self->scene = self->scene + 1;
            return;
        }
        case 13:
        case 17:
        case 19:
        case 23:
            break;
        case 15:
        {
            Float motionFrame = self->model.motionFrame;
            if (game_dpfgt(fptodp(motionFrame), 0x404a000000000000))
            {
                uint64_t fptodp2 = fptodp(motionFrame);
                if (game_dpflt(fptodp2, 0x404a266666666666))
                    ComMenuSePlay(19);
            }
            break;
        }
        default:
            if (motionState != 3)
                return;
            self->busy = 0;
            return;
        }
        if (motionState != 3)
            return;
        if (self->half12E2 >= 400)
        {
            self->busy = 0;
            return;
        }
        self->busy = 1;
        CWeaponLevelUp_Initialize(self);
    }

    // void CWeaponLevelUp::Draw(): the level-up drawn.
    DC_FUNCTION(0x237930, "Draw__14CWeaponLevelUpFv", void, CWeaponLevelUp_Draw, (Pointer<CWeaponLevelUp> self))
    {
        Frame<0xb0> frame;
        Pointer<WeaponLevelUpDrawFrame> weaponLevelUpDrawFrame(frame + 0x0);
        World &w = world();
        int scene = self->scene;
        if (scene && self->timer >= 0.0f)
        {
            int n = 128;
            if (scene == 6 && CCharacter_GetNowTime(AddressOf(self, model)) >= 134.0f)
            {
                MenuTextureReload(w.menuTexBlock);
                DrawIconParts(90, 306, 208, 0, 640, 128, self->breakRecord.weaponId);
            }
            if (self->model.rootFrame)
            {
                MenuTextureReload(self->textureGroup);
                callAt<void>(self->model.vtable->step, AddressOf(self, model));
                callAt<void>(self->model.vtable->draw, AddressOf(self, model));
            }
            MenuTextureReload(w.battleMenuReadBlock);
            int scene2 = self->scene;
            if (uint32_t(scene2) < 10)
            {
                jumpTable();
                switch (scene2)
                {
                case 0:
                case 1:
                case 4:
                case 7:
                    return;
                case 2:
                {
                    int i = 0;
                    for (int i2 = 0; turn(i2 < 5); i2++)
                    {
                        int attachItems = self->attachItems[i2];
                        if (attachItems < 81)
                            break;
                        weaponLevelUpDrawFrame->iconItems[i2] = attachItems;
                        weaponLevelUpDrawFrame->iconValues[i2] = uint16_t(self->attachValues[i2]);
                        i++;
                    }
                    if (i <= 0)
                        return;
                    Float f2 = 6.2831855f / Float(i);
                    Float f3 = f2 / 140.0f;
                    Float timer = self->timer;
                    Float f4 = 128.0f - 128.0f * (timer / 140.0f);
                    if (timer >= 100.0f)
                    {
                        n = 128 - (fptosi(timer - 100.0f) << 2);
                        if (n < 0)
                            n = 0;
                    }
                    MenuTextureReload(w.menuTexBlock);
                    for (int i2 = 0; turn(i2 < i); i2++)
                    {
                        Float f5 = f3 * self->timer + f2 * Float(i2);
                        Float f6 = f4 * cosf(f5);
                        Float f7 = f4 * sinf(f5);
                        Float f8 = 320.0f + f6 - 12.0f;
                        fptosi(f8);
                        Float f9 = 224.0f + f7 - 12.0f;
                        fptosi(f9);
                        int fptosi2 = fptosi(f8);
                        int fptosi3 = fptosi(f9);
                        DrawIconParts(weaponLevelUpDrawFrame->iconItems[i2], fptosi2, fptosi3, 0, 640, n, weaponLevelUpDrawFrame->iconValues[i2]);
                    }
                    break;
                }
                }
            }
            CWeaponLevelUp_DrawMes(self);
        }
    }

    // void CWeaponLevelUp::SetStatusBreak(WEAPON_HAVE *, CCharacter *, ...): a weapon's build-up: its values and
    // attachments carried over, its effect loaded.
    DC_FUNCTION(0x2368d0, "SetStatusBreak__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_SetStatusBreak, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x90> frame;
        Pointer<SetStatusBreakFrame> setStatusBreakFrame(frame + 0x0);
        Pointer<AttachList> attachList(frame + 0x60);
        if (!a1)
        {
            printf(0x29f3f8 /* "src is NULL\n" */, a1, a2, a3, a4);
            return;
        }
        self->textureGroup = a4;
        self->kind = 1;
        self->scene = 4;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, 1);
        self->word12D8 = a2;
        self->weaponHave = Pointer<WeaponHave>(a1);
        memset(AddressOf(self, breakRecord), 0, 32);
        self->breakRecord.itemId = 90;
        self->breakRecord.weaponId = uint16_t(self->weaponHave->weaponId);
        self->breakRecord.weaponLevel = uint16_t(self->weaponHave->level);
        copyBytes(AddressOf(setStatusBreakFrame, stats[0]), 0x2a21d8, 8);
        Pointer<WeaponHave> weaponHave = self->weaponHave;
        setStatusBreakFrame->stats[0] = uint16_t(weaponHave->attack);
        setStatusBreakFrame->stats[1] = uint16_t(weaponHave->endurance);
        setStatusBreakFrame->stats[2] = uint16_t(weaponHave->speed);
        setStatusBreakFrame->stats[3] = uint16_t(weaponHave->magic);
        for (int i = 0; turn(i < 4); i++)
            self->breakRecord.values[i] = fptosi(0.6f * Float(setStatusBreakFrame->stats[i]));
        for (int i = 0; turn(i < 5); i++)
            self->breakRecord.elements[i] = fptosi(Float(Pointer<WeaponHave>(i + self->weaponHave.address)->elementValues[0]) * 0.6f);
        for (int i = 0; turn(i < 10); i++)
            self->breakRecord.vsValues[i] = fptosi(Float(Pointer<WeaponHave>(i + self->weaponHave.address)->vsValues[0]) * 0.6f);
        int statusFlags = int16_t(self->weaponHave->statusFlags);
        memset(attachList, 0, 32);
        attachList->weaponId = uint16_t(self->breakRecord.weaponId);
        for (int i = 0; turn(i < 6); i++)
        {
            int weaponHave2 = self->weaponHave.address;
            if (Pointer<AttachList>(i * 32 + weaponHave2 + 40)->itemId >= 81)
            {
                Float f2 = 1.0f;
                if (Pointer<WeaponHave>(i + weaponHave2)->attachBytes[0] == 3)
                    f2 = 2.0f;
                AttachMentValuePlus(attachList, a1 + i * 32 + 40, f2);
                Pointer<WeaponHave> weaponHave3(i * 32 + self->weaponHave.address);
                if (weaponHave3->attach[0].itemId == 90)
                {
                    int statusFlags2 = weaponHave3->attach[0].statusFlags;
                    if (statusFlags2 && statusFlags2 != 1)
                        statusFlags = int16_t(statusFlags | statusFlags2);
                }
            }
        }
        AttachMentValuePlus(AddressOf(self, breakRecord), attachList, 0.6f);
        int weaponOptionStatus = int16_t(CheckWeaponOptionStatus(int16_t(statusFlags)));
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        Pointer<AttachList> attachList2(dngStatus + 34044 + (GetBoardSpace(90, AddressOf(setStatusBreakFrame, boardSpace)) << 5));
        memcpy(attachList2, AddressOf(self, breakRecord), 32);
        attachList2->itemId = 90;
        attachList2->weaponLevel = uint16_t(self->weaponHave->level);
        attachList2->weaponId = uint16_t(self->weaponHave->weaponId);
        attachList2->statusFlags = weaponOptionStatus;
    }

    // CWeaponLevelUp::CMenuEffectDataLoad(i *): it calls MenuCalcBufAlignment, IsLastWeapon, printf, strcat,
    // StartReadBG, LoadFileBG, SndSPSeLoadBG, ReadBG.
    DC_FUNCTION(0x236000, "CMenuEffectDataLoad__14CWeaponLevelUpFP1i", void, CWeaponLevelUp_CMenuEffectDataLoad, (Pointer<CWeaponLevelUp> self, int a1, int a2))
    {
        Frame<0xf0> frame;
        Pointer<WeaponLevelUpEffectLoadFrame> weaponLevelUpEffectLoadFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x50);
        Pointer<char> text(frame + 0x70);
        Pointer<uint32_t> values2(frame + 0xb0);
        Pointer<uint32_t> values3(frame + 0xd8);
        self->loadBuffer = a1;
        self->loadBuffer = MenuCalcBufAlignment(self->loadBuffer);
        Float fileName4 = asFloat(levelUpEffectFiles().fileName4);
        copyBytes(values, 0x295850, 16);
        values[4] = fileName4.bits;
        copyBlock(text, 0x295870 /* "commenu/effect/" */, 64, 16);
        Float fileNo8To11 = asFloat(levelUpEffectFileNo().fileNo8To11);
        int fileNo12To13 = levelUpEffectFileNo().fileNo12To13;
        copyBytes(values3, 0x2958b0, 8);
        values3[2] = fileNo8To11.bits;
        *Pointer<uint16_t>(values3.address + 12) = fileNo12To13;
        uint64_t seNo8To11 = levelUpEffectSeNo().seNo8To11;
        Float seNo12To13 = asFloat(levelUpEffectSeNo().seNo12To13);
        copyBytes(values2, 0x2958c0, 16);
        *Pointer<uint64_t>(values2.address + 16) = seNo8To11;
        values2[6] = seNo12To13.bits;
        int fileNos = Pointer<CMenuEffectDataLoadFrame>(a2 + bytes.address)->fileNos[0];
        int seNos = weaponLevelUpEffectLoadFrame.as<CMenuEffectDataLoadFrame>()->seNos[a2];
        if (a2 == 2 && IsLastWeapon(self->weaponIndex))
        {
            seNos = 21;
            printf(0x29f3c8 /* "last weapon\n" */);
        }
        strcat(text, values[fileNos]);
        StartReadBG();
        LoadFileBG(text, self->loadBuffer, AddressOf(weaponLevelUpEffectLoadFrame, fileSize));
        if (seNos >= 0)
        {
            self->loadBuffer += ((weaponLevelUpEffectLoadFrame->fileSize >> 4) + 1) << 4;
            self->loadBuffer = MenuCalcBufAlignment(self->loadBuffer);
            SndSPSeLoadBG(seNos, self->loadBuffer, AddressOf(weaponLevelUpEffectLoadFrame, fileSize));
            printf(0x29f3e0 /* "effect snd size = %d\n" */, weaponLevelUpEffectLoadFrame->fileSize);
            self->loadBuffer += ((weaponLevelUpEffectLoadFrame->fileSize >> 4) + 1) << 4;
        }
        ReadBG();
    }

    // CWeaponLevelUp::Initialize(): it calls memset.
    DC_FUNCTION(0x2361f0, "Initialize__14CWeaponLevelUpFv", void, CWeaponLevelUp_Initialize, (Pointer<CWeaponLevelUp> self))
    {
        memset(self, -1, 248);
        memset(AddressOf(self, breakRecord), 0, 32);
        self->model.rootFrame = nullptr;
        self->loadBuffer = 0;
        self->weaponHave = nullptr;
        self->word12D0 = 0;
        self->busy = 0;
        self->timer = -1.0f;
        self->scene = 0;
        self->kind = -1;
        self->textureGroup = -1;
        self->weaponIndex = -1;
        self->half12E2 = 0;
        self->word12E4 = 0;
        self->brokenAttachCount = 0;
        self->half12EA = 0;
        self->byte12E0 = 0;
        self->byte12E1 = 0;
    }

    // CWeaponLevelUp::SetLevelUpValue(WEAPON_HAVE *, CCharacter *, i *): it calls printf,
    // CWeaponLevelUp::CMenuEffectDataLoad, memcpy, GetWeaponData, memset, AttachMentValuePlus, CheckWeaponOptionStatus,
    // rand.
    DC_FUNCTION(0x236280, "SetLevelUpValue__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_SetLevelUpValue, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<SetLevelUpValueFrame> setLevelUpValueFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        if (!a1)
        {
            printf(0x29f3f8 /* "src is NULL\n" */, a1, a2, a3, a4);
            return;
        }
        self->textureGroup = a4;
        self->kind = 0;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, 0);
        self->brokenAttachCount = 0;
        self->word12D8 = a2;
        self->weaponHave = Pointer<WeaponHave>(a1);
        memcpy(self, self->weaponHave, 248);
        Pointer<WeaponData> weaponData(GetWeaponData(self->weapon.weaponId));
        memset(AddressOf(setLevelUpValueFrame, summed), 0, 32);
        int n = 1 | self->weapon.statusFlags;
        for (int i = 0; turn(i < 6); i++)
        {
            if (Pointer<WeaponData>(i + weaponData.address)->slots[0] > 0 && self->weapon.attach[i].itemId >= 81)
            {
                Float f2 = 1.0f;
                if (self->weapon.attachBytes[i] == 3)
                    f2 = 2.0f;
                AttachMentValuePlus(AddressOf(setLevelUpValueFrame, summed), AddressOf(self, weapon.attach[i]), f2);
                if (self->weapon.attach[i].itemId == 90)
                {
                    self->brokenAttachCount++;
                    int statusFlags = self->weapon.attach[i].statusFlags;
                    if (statusFlags && statusFlags != 1)
                        n = n | statusFlags;
                }
            }
        }
        int weaponOptionStatus = CheckWeaponOptionStatus(n);
        self->weapon.statusFlags |= weaponOptionStatus;
        self->weapon.attack += setLevelUpValueFrame->summed.values[0];
        int attackMax = weaponData->attackMax;
        if (attackMax < self->weapon.attack)
            self->weapon.attack = attackMax;
        self->weapon.endurance += setLevelUpValueFrame->summed.values[1];
        if (self->weapon.endurance >= 100)
            self->weapon.endurance = 99;
        self->weapon.speed += setLevelUpValueFrame->summed.values[2];
        if (self->weapon.speed >= 100)
            self->weapon.speed = 99;
        self->weapon.magic += setLevelUpValueFrame->summed.values[3];
        int magicMax = weaponData->magicMax;
        if (magicMax < self->weapon.magic)
            self->weapon.magic = magicMax;
        for (int i = 0; turn(i < 5); i++)
        {
            int n2 = Pointer<CWeaponLevelUp>(i + self.address)->weapon.elementValues[0] + Pointer<AttachList>(i + bytes.address)->elements[96];
            if (n2 >= 99)
                Pointer<CWeaponLevelUp>(i + self.address)->weapon.elementValues[0] = 99;
            else
                Pointer<CWeaponLevelUp>(i + self.address)->weapon.elementValues[0] = n2;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            int n2 = Pointer<CWeaponLevelUp>(i + self.address)->weapon.vsValues[0] + Pointer<AttachList>(i + bytes.address)->vsValues[96];
            if (n2 >= 99)
                Pointer<CWeaponLevelUp>(i + self.address)->weapon.vsValues[0] = 99;
            else
                Pointer<CWeaponLevelUp>(i + self.address)->weapon.vsValues[0] = n2;
        }
        if (self->weapon.maxWhp >= 99)
            self->weapon.maxWhp = 99;
        memset(AddressOf(self, attachItems[0]), 0, 10);
        memset(AddressOf(self, attachValues[0]), 0, 10);
        int i = 0;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            int itemId = self->weapon.attach[i2].itemId;
            if (itemId >= 81)
            {
                self->attachItems[i] = itemId;
                self->attachValues[i] = 0;
                int attachItems = self->attachItems[i];
                if (attachItems >= 91 && attachItems < 95)
                    self->attachValues[i] = *Pointer<uint16_t>((self->weapon.attach[i2].itemId << 1) + (i2 * 32 + self.address) - 134);
                if (self->attachItems[i] == 90)
                    self->attachValues[i] = uint16_t(self->weapon.attach[i2].weaponId);
                i++;
            }
        }
        memset(AddressOf(self->weaponHave, attach[0]), 0, 192);
        memset(AddressOf(self, weapon.attach[0]), 0, 192);
        for (int i2 = 0; turn(i2 < 6); i2++)
            self->weaponHave->attach[i2].itemId = -1;
        int n2 = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 5)
            {
                memcpy(self->weaponHave, self, 248);
                self->scene = 1;
                return;
            }
            loopTurned();
            int slots = Pointer<WeaponData>(i2 + weaponData.address)->slots[0];
            if (slots > 0 && slots != 2)
            {
                if (n2)
                    Pointer<CWeaponLevelUp>(i2 + self.address)->weapon.attachBytes[0] = 0;
                else if (rand() % 50 == 5)
                {
                    Pointer<CWeaponLevelUp>(i2 + self.address)->weapon.attachBytes[0] = 3;
                    n2 = 1;
                }
                else
                    Pointer<CWeaponLevelUp>(i2 + self.address)->weapon.attachBytes[0] = 0;
            }
            i2++;
        }
    }

    // CWeaponLevelUp::SetLevelUpWeaponData(): it calls GetWeaponData, rand.
    DC_FUNCTION(0x236770, "SetLevelUpWeaponData__14CWeaponLevelUpFv", void, CWeaponLevelUp_SetLevelUpWeaponData, (Pointer<CWeaponLevelUp> self))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(self->weaponHave->weaponId));
        Pointer<WeaponHave> weaponHave = self->weaponHave;
        weaponHave->attack++;
        Pointer<WeaponHave> weaponHave2 = self->weaponHave;
        int attackMax = weaponData->attackMax;
        if (attackMax < weaponHave2->attack)
            weaponHave2->attack = attackMax;
        Pointer<WeaponHave> weaponHave3 = self->weaponHave;
        weaponHave3->endurance++;
        Pointer<WeaponHave> weaponHave4 = self->weaponHave;
        if (weaponHave4->endurance >= 100)
            weaponHave4->endurance = 99;
        Pointer<WeaponHave> weaponHave5 = self->weaponHave;
        weaponHave5->speed++;
        Pointer<WeaponHave> weaponHave6 = self->weaponHave;
        if (weaponHave6->speed >= 100)
            weaponHave6->speed = 99;
        Pointer<WeaponHave> weaponHave7 = self->weaponHave;
        weaponHave7->magic++;
        Pointer<WeaponHave> weaponHave8 = self->weaponHave;
        int magicMax = weaponData->magicMax;
        if (magicMax < weaponHave8->magic)
            weaponHave8->magic = magicMax;
        int n = int(AddressOf(self->weaponHave, maxWhp).address);
        int rand2 = rand();
        Member(WeaponHave, maxWhp, uint32_t(n)) = Member(WeaponHave, maxWhp, uint32_t(n)) + 1 + rand2 % 3;
        Pointer<WeaponHave> weaponHave9 = self->weaponHave;
        if (weaponHave9->maxWhp >= 100)
            weaponHave9->maxWhp = 99;
        self->weaponHave->abs = 0;
    }

    // CWeaponLevelUp::SetBuildUp(WEAPON_HAVE *, CCharacter *, i *): it calls CWeaponLevelUp::CMenuEffectDataLoad,
    // memcpy, SetWeaponBuildValue, ClearFishMardanGarayanNum, printf.
    DC_FUNCTION(0x236c30, "SetBuildUp__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_SetBuildUp, (Pointer<CWeaponLevelUp> self, Pointer<WeaponHave> a1, int a2, int a3, int a4))
    {
        if (!a1)
            return;
        self->textureGroup = a4;
        self->kind = 2;
        self->scene = 7;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, self->kind);
        self->word12D8 = a2;
        self->weaponHave = a1;
        memcpy(self, self->weaponHave, 248);
        SetWeaponBuildValue(self, self->weaponIndex);
        int weaponId = a1->weaponId;
        if (weaponId != 278 && weaponId != 279)
            return;
        ClearFishMardanGarayanNum();
        printf(0x29f410 /* "mardan num clear!!\n" */);
    }

    // CWeaponLevelUp::WepRecover(WEAPON_HAVE *, CCharacter *, i *): it calls CWeaponLevelUp::CMenuEffectDataLoad.
    DC_FUNCTION(0x236d00, "WepRecover__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i", void, CWeaponLevelUp_WepRecover, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4))
    {
        if (!a1)
            return;
        if (!a2)
            return;
        if (!a3)
            return;
        self->textureGroup = a4;
        self->kind = 3;
        self->scene = 10;
        self->motionNo = 0;
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, self->kind);
        self->word12D8 = a2;
        self->weaponHave = Pointer<WeaponHave>(a1);
    }

    // CWeaponLevelUp::CureEffect(int, int, i *, int): it calls CWeaponLevelUp::CMenuEffectDataLoad.
    DC_FUNCTION(0x236d90, "CureEffect__14CWeaponLevelUpFiiP1ii", void, CWeaponLevelUp_CureEffect, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3, int a4, int a5))
    {
        CWeaponLevelUp_CMenuEffectDataLoad(self, a3, a5);
        self->textureGroup = a4;
        self->kind = a5;
        self->scene = ((self->kind - 4) << 1) + 12;
        self->motionNo = self->kind - 4;
        if (a5 == 13)
            self->motionNo = 2;
        else
        {
            if (self->kind >= 7)
                self->motionNo--;
            if (self->kind >= 10)
                self->motionNo--;
        }
        self->cureX = Float(a1);
        self->cureY = Float(a2);
    }

    // CWeaponLevelUp::InitSnd(): a leaf (no calls).
    DC_FUNCTION(0x236e90, "InitSnd__14CWeaponLevelUpFv", void, CWeaponLevelUp_InitSnd, (Pointer<CWeaponLevelUp> self))
    {
        self->bgmRestore = -1;
        self->bgmVolume = 0;
        self->bgmTarget = 0;
        self->bgmStep = 0;
    }

    // CWeaponLevelUp::SetSnd(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x236eb0, "SetSnd__14CWeaponLevelUpFiii", void, CWeaponLevelUp_SetSnd, (Pointer<CWeaponLevelUp> self, int a1, int a2, int a3))
    {
        self->bgmRestore = a1;
        self->bgmVolume = uint16_t(self->bgmRestore);
        self->bgmTarget = a2;
        if (a2 < a1)
            self->bgmStep = 0 - a3;
        if (a1 >= a2)
            return;
        self->bgmStep = a3;
    }

    // CWeaponLevelUp::StepSnd(): it calls SndSetBgmVol.
    DC_FUNCTION(0x236ef0, "StepSnd__14CWeaponLevelUpFv", void, CWeaponLevelUp_StepSnd, (Pointer<CWeaponLevelUp> self))
    {
        int bgmStep = self->bgmStep;
        if (!bgmStep)
            return;
        self->bgmVolume += bgmStep;
        SndSetBgmVol(self->bgmVolume);
        if (self->bgmStep > 0)
        {
            int bgmTarget = self->bgmTarget;
            if (self->bgmVolume >= bgmTarget)
            {
                self->bgmVolume = bgmTarget;
                self->bgmStep = 0;
            }
        }
        if (self->bgmStep >= 0)
            return;
        int bgmTarget = self->bgmTarget;
        if (bgmTarget < self->bgmVolume)
            return;
        self->bgmVolume = bgmTarget;
        self->bgmStep = 0;
    }

    // CWeaponLevelUp::CheckSnd(): it calls printf, SndGetBgmVol, SndSetBgmVol, CWeaponLevelUp::InitSnd.
    DC_FUNCTION(0x236f90, "CheckSnd__14CWeaponLevelUpFv", void, CWeaponLevelUp_CheckSnd, (Pointer<CWeaponLevelUp> self))
    {
        printf(0x29f428 /* "snd check\n" */);
        if (self->bgmRestore > 0 || self->bgmStep)
        {
            int sndGetBgmVol = SndGetBgmVol();
            if (sndGetBgmVol != self->bgmVolume)
                SndSetBgmVol(sndGetBgmVol);
        }
        CWeaponLevelUp_InitSnd(self);
    }

    // CWeaponLevelUp::DrawMes(): it calls GetCommonItemInfo, ClsMes::MakeMesWin, MenuTextureReload, DrawMenuClsMes.
    DC_FUNCTION(0x237ca0, "DrawMes__14CWeaponLevelUpFv", void, CWeaponLevelUp_DrawMes, (Pointer<CWeaponLevelUp> self))
    {
        Frame<0x40> frame;
        Pointer<WeaponLevelUpDrawMesFrame> weaponLevelUpDrawMesFrame(frame + 0x0);
        if (self->busy)
            return;
        if (self->kind == -1)
            return;
        int scene = self->scene;
        if (uint32_t(scene) < 8)
        {
            jumpTable();
            switch (scene)
            {
            case 3:
            case 6:
                break;
            default:
                return;
            }
        }
        int half12E2 = 0;
        copyBytes(AddressOf(weaponLevelUpDrawMesFrame, textVar), 0x2a21e0, 16);
        if (scene != 25)
        {
            if (scene != 31)
            {
                if (scene != 27)
                {
                    if (scene != 29)
                    {
                        if (scene != 23)
                        {
                            if (scene != 21)
                            {
                                if (scene != 11)
                                {
                                    if (scene != 9)
                                    {
                                        if (scene != 6)
                                        {
                                            if (scene == 3)
                                            {
                                                half12E2 = 400;
                                                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(self->weapon.weaponId));
                                                weaponLevelUpDrawMesFrame->textVar = commonItemInfo->message + 100;
                                                weaponLevelUpDrawMesFrame->number = self->weapon.level + 1;
                                            }
                                        }
                                        else
                                        {
                                            half12E2 = 401;
                                            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(self->breakRecord.weaponId));
                                            weaponLevelUpDrawMesFrame->textVar = commonItemInfo->message + 100;
                                            weaponLevelUpDrawMesFrame->number = self->breakRecord.weaponLevel;
                                        }
                                    }
                                    else
                                    {
                                        half12E2 = 402;
                                        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(self->weaponHave->weaponId));
                                        weaponLevelUpDrawMesFrame->textVar = commonItemInfo->message + 100;
                                        weaponLevelUpDrawMesFrame->number = 0;
                                    }
                                }
                                else
                                {
                                    half12E2 = 403;
                                    Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(self->weaponHave->weaponId));
                                    weaponLevelUpDrawMesFrame->textVar = commonItemInfo->message + 100;
                                    weaponLevelUpDrawMesFrame->number = self->weaponHave->level;
                                }
                            }
                            else
                            {
                                half12E2 = 404;
                                weaponLevelUpDrawMesFrame->textVar = self->half12E2 + 50;
                                weaponLevelUpDrawMesFrame->number = self->word12E4;
                            }
                        }
                        else
                            half12E2 = self->half12E2;
                    }
                    else
                    {
                        half12E2 = 405;
                        weaponLevelUpDrawMesFrame->textVar = self->half12E2 + 50;
                    }
                }
                else
                {
                    half12E2 = 406;
                    weaponLevelUpDrawMesFrame->textVar = self->half12E2 + 50;
                }
            }
            else
            {
                half12E2 = 407;
                weaponLevelUpDrawMesFrame->number = self->word12E4;
            }
        }
        else
        {
            half12E2 = 408;
            weaponLevelUpDrawMesFrame->textVar = self->half12E2 + 50;
        }
        if (commonMenuMes1().mesId != half12E2 || commonMenuMes1().textVars[0] != weaponLevelUpDrawMesFrame->textVar || commonMenuMes1().numbers[0] != weaponLevelUpDrawMesFrame->number)
        {
            commonMenuMes1().numberSigned = 1;
            commonMenuMes1().numberZero = 0;
            commonMenuMes1().numberNarrow = 0;
            commonMenuMes1().anchorMode = 0;
            int scene2 = self->scene;
            if (scene2 == 29 || scene2 == 27 || scene2 == 31 || scene2 == 21 || scene2 == 23)
            {
                commonMenuMes1().numberSigned = 0;
                commonMenuMes1().numberZero = 1;
                commonMenuMes1().anchorMode = 5;
            }
            commonMenuMes1().textVars[0] = weaponLevelUpDrawMesFrame->textVar;
            commonMenuMes1().numbers[0] = weaponLevelUpDrawMesFrame->number;
            commonMenuMes1().mesId = -1;
            ClsMes_MakeMesWin(CommonMenuMes1, half12E2);
        }
        commonMenuMes1().fitToText = 1;
        MenuTextureReload(commonMenuMes1().fontTexture);
        int n = 356;
        int scene2 = self->scene;
        if (scene2 == 29 || scene2 == 27 || scene2 == 31 || scene2 == 23 || scene2 == 21)
            n = 256;
        if (self->kind == 3)
        {
            commonMenuMes1().numberSigned = 1;
            commonMenuMes1().numberZero = 0;
            commonMenuMes1().numberNarrow = 0;
            n = 256;
            commonMenuMes1().anchorMode = 5;
        }
        DrawMenuClsMes(CommonMenuMes1, n, 150);
    }
}
