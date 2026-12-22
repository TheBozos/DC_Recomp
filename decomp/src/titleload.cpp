// The title overlay's data load for its opening (LoadData at 0x1DB5420): the four dancers' packs, the two set
// models, the dancers' places, a model, the effect group with its buffer and the shadow model; and the shadow's draw
// (DrawShadow). The effect buffer and the shadow model left guest RAM for the native world (world.h:
// titleEffectBuffer, titleShadowModel); the group itself (gp - 0x6728) stays, its address is taken.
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

    // void LoadData() (0x1DB5420, the opening's): the four dancers (0x11B0 apart from 0x1DEFEE0) from the pack (gp -
    // 0x746C), named by 0x1DD63F0's four pointers, their frames' attributes set (1, 4), 10 at + 0x2F0, gp - 0x7F00
    // (0.05) at + 0x2F8, + 0x304 and + 0x308 cleared; 115 at 0x1DF1380. After a wait each set model (0x1DF6900 from
    // 0x1DDDD08, 0x1DF7AB0 from 0x1DDDD18) initialized, its MDS loaded into its + 0xBC, attributes set; the second's
    // frame 0x1DDDD28 scaled by 0x1DD6400's vector. The dancers placed (InitDancerPos); after a wait the model from
    // 0x1DDDD30 (into 0x1E1E57C) at (0, 50, 20); the effect group (gp - 0x6728) over a 0x3200-byte buffer, 50 effects,
    // cleared; the shadow model from 0x1DDDD40.
    DC_OVERLAY_FUNCTION(title, 0x1db5420, "LoadData__Fv", void, LoadData_title, ())
    {
        Frame<0x170> frame;
        Pointer<TitleLoadDataFrame> titleLoadDataFrame(frame + 0x0);
        World &w = world();
        static constexpr int kSetsAttr[] = {160, 0x100};
        static constexpr int kSetsChara[] = {0x1df6900, 0x1df7ab0};
        static constexpr int kSetsName[] = {0x1dddd08, 0x1dddd18};
        // The two set models: the character, its pack name, its attribute record and the return sites (its
        // Initialize, GetPackFile, LoadMDSFile, CFrameAttr and SetAttr; the wait before it).
        uint32_t n = 0;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1dd63f0);
        for (int i = 0; turn(i < 4); i++)
        {
            CCharacter_LoadPackData(Chara_3 + i, w.readBuffer, titleLoadDataFrame->packNames[i], CharaDataBuffer, 0);
            CFrameAttr_construct(frame + 0x40);
            *Pointer<uint8_t>(frame + 0x48) = 0;
            CFrame_SetAttr(Chara_3[i].rootFrame, frame + 0x40, 1, 4);
            Chara_3[i].motionFrame = 10.0f;
            Chara_3[i].motionSpeed = 0.05f;
            Chara_3[i].stepMotion = 0;
            Chara_3[i].lastMotion = 0;
        }
        opChara(g_machine.ram, 1).motionFrame = 115.0f;
        for (;;)
        {
            wait_now_loading_vsync();
            CCharacter_Initialize(kSetsChara[int(n)]);
            *Pointer<uint32_t>(kSetsChara[int(n)] + 188) = LoadMDSFile2(GetPackFile2(w.readBuffer, kSetsName[int(n)], 0), CharaDataBuffer + 4, 6, 0, 0);
            CFrameAttr_construct(titleLoadDataFrame.address + kSetsAttr[int(n)]);
            *Pointer<uint8_t>(titleLoadDataFrame.address + kSetsAttr[int(n)] + 8) = 0;
            CFrame_SetAttr(*Pointer<uint32_t>(kSetsChara[int(n)] + 188), titleLoadDataFrame.address + kSetsAttr[int(n)], 1, 4);
            if (n)
                break;
            n = 1;
        }
        *Pointer<Quad>(frame + 0x160) = *Pointer<Quad>(0x1dd6400);
        CFrame_ScaleBoundBox(CFrame_SearchFrame(opChara(g_machine.ram, 7).rootFrame, 0x1dddd28 /* "body" */), frame + 0x160);
        InitDancerPos();
        wait_now_loading_vsync();
        titleCloudSky().rootFrame = Pointer<CFrame>(LoadMDSFile(GetPackFile2(w.readBuffer, 0x1dddd30 /* "01cloud.mds" */, 0), 2, 0));
        CCharacter_SetPosition3(Cloud, 0.0f, 50.0f, 20.0f);
        w.titleEffectBuffer = CDataAlloc2_1_Alloc(MapDataBuffer, 12800);
        CEffectGroup_Initialize(Smoke, w.titleEffectBuffer, 50);
        CEffectGroup_Clear(Smoke);
        w.titleShadowModel = LoadMDSFile(GetPackFile2(w.readBuffer, 0x1dddd40 /* "ashikage.mds" */, 0), 2, 0);
    }
    DC_OVERLAY_WAITS(title, 0x1db5420);
    // void DrawShadow(float x, float height, float z): the ambient light (0x1DD6790's colour) darkened by 10 x the
    // height, nothing when that leaves none, at most opAShade; the shadow model at (x, gp - 0x7C20 (0.05), z),
    // turned (gp - 0x7C1C (1.55), atan2f(x, z), 0) and drawn; the ambient back to 0x251C00's.
    DC_OVERLAY_FUNCTION(title, 0x1db7a80, "DrawShadow__Ffff", void, DrawShadow, (Float x4, Float height, Float z))
    {
        Frame<0x30> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1dd6790);
        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x2c)) - 10.0f * height;
        *Pointer<uint32_t>(frame + 0x2c) = f2.bits;
        if (f2 > 0.0f)
        {
            Float opAShade = w.opAShade;
            if (f2 > opAShade)
                *Pointer<uint32_t>(frame + 0x2c) = opAShade.bits;
            MGSetAmbient(frame + 0x20);
            Float atan2f2 = atan2f(x4, z);
            CFrame_SetPosition2(w.titleShadowModel, x4, 0.05f, z);
            CFrame_SetRotation(w.titleShadowModel, 1.553343f, atan2f2, 0.0f);
            MGDraw(w.titleShadowModel);
            MGSetAmbient(ambientlight);
        }
    }

    // void DataLoad(): the title's data read.
    DC_OVERLAY_FUNCTION(title, 0x1dcb2b0, "DataLoad__Fv", void, DataLoad, ())
    {
        World &w = world();
        if (titleScript().dataLoad != -1)
        {
            do
            {
            } while (turn(ReadBGSync()));
        }
        int dataLoad = titleScript().dataLoad;
        if (uint32_t(dataLoad) < 10)
        {
            jumpTable();
            switch (dataLoad)
            {
            case 0:
                LoadFile(0x1ddffb0 /* "rmdat/rmdat1.pak" */, w.readBuffer, 0);
                break;
            case 1:
                LoadFileBG(0x1ddffd0 /* "rmdat/rmdat2.pak" */, w.readBuffer, 0);
                break;
            case 2:
                LoadFileBG(0x1ddfff0 /* "rmdat/rmdat3.pak" */, w.readBuffer, 0);
                break;
            case 3:
                LoadFileBG(0x1de0010 /* "rmdat/rmdat4.pak" */, w.readBuffer, 0);
                break;
            case 4:
                LoadFileBG(0x1de0030 /* "rmdat/rmdat5.pak" */, w.readBuffer, 0);
                break;
            case 5:
                LoadFileBG(0x1de0050 /* "rmdat/rmdat6.pak" */, w.readBuffer, 0);
                break;
            case 6:
                LoadFileBG(0x1de0070 /* "rmdat/rmdat7.pak" */, w.readBuffer, 0);
                break;
            case 7:
                LoadFileBG(0x1de0090 /* "rmdat/rmdat8.pak" */, w.readBuffer, 0);
                break;
            case 8:
                LoadFileBG(0x1de00b0 /* "rmdat/rmdat9.pak" */, w.readBuffer, 0);
                break;
            default:
                LoadFileBG(0x1de00d0 /* "rmdat/title.pak" */, w.readBuffer, 0);
                break;
            }
        }
        titleScript().dataLoad = -1;
        if (titleScript().initAct != -1)
        {
            do
            {
            } while (turn(ReadBGSync()));
            StartReadBG();
        }
        int initAct = titleScript().initAct;
        if (uint32_t(initAct) < 10)
        {
            jumpTable();
            switch (initAct)
            {
            case 0:
                InitProcA();
                break;
            case 1:
                InitProcB();
                break;
            case 2:
                InitProcC();
                break;
            case 3:
                InitProcD();
                break;
            case 4:
                InitProcE();
                break;
            case 5:
                InitProcF();
                break;
            case 6:
                InitProcG();
                break;
            case 7:
                InitProcH();
                break;
            case 8:
                InitProcI();
                break;
            default:
                InitProcTitle();
                break;
            }
        }
        titleScript().initAct = -1;
    }
    DC_OVERLAY_WAITS(title, 0x1dcb2b0);

    // void InitProcTitle(): the title's process set up.
    DC_OVERLAY_FUNCTION(title, 0x1dd1760, "InitProcTitle__Fv", void, InitProcTitle, ())
    {
        Frame<0x50> frame;
        int i = 0x1ddba70;
        int i2 = frame + 0x10;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        *Pointer<uint32_t>(frame + 0x34) = GetPackFile2(world().readBuffer, 0x1de0bc8 /* "title.img" */, 0);
        CTextureManager_Initialize(TexManager, 16352);
        CTextureManager_LoadTextureBlock2(TexManager, -1, frame + 0x10);
    }

    // ShisaiShadow(): it calls CTextureManager::ReloadTexture, CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db79b0, "ShisaiShadow__Fv", void, ShisaiShadow, ())
    {
        Frame<0x80> frame;
        CTextureManager_ReloadTexture(TexManager, 0, 6);
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 2).rootFrame, 0x1dddf40 /* "eff93" */), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 2).rootFrame, 0x1dddf48 /* "eff99" */), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x74)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
    }

    // DrawProcI(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // sceVu0CopyMatrix, MGSetPLight, CTextureManager::GetTexture, MGBeginDrawShadow and others.
    DC_OVERLAY_FUNCTION(title, 0x1dd14c0, "DrawProcI__Fv", int, DrawProcI, ())
    {
        Frame<0xb0> frame;
        CTextureManager_ReloadTexture(TexManager, 0, 10);
        CMap_Draw(OP_GroundMap);
        CMap_Draw(OP_BuildingMap);
        if (titleScript().step == 18)
            CMap_Draw(OP_BuildingMap2);
        if (titleScript().actors[1].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, titleCharaTex().texSlot[1]);
            CCharacter_Step(Chara_3 + 1);
            CCharacter_Draw(Chara_3 + 1);
        }
        if (titleScript().actors[2].on)
        {
            CTextureManager_ReloadTexture(TexManager, 0, titleCharaTex().texSlot[2]);
            CCharacter_Step(Chara_3 + 2);
            CCharacter_Draw(Chara_3 + 2);
        }
        if (titleScript().actors[0].on)
        {
            sceVu0CopyMatrix(frame + 0x20, light.address);
            sceVu0CopyMatrix(frame + 0x60, lightcolor.address);
            titleLightMatrix().m10 = 1.3f;
            MGSetPLight(light, lightcolor);
            CTextureManager_ReloadTexture(TexManager, 0, 23);
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x1de0488 /* "shadow_buff" */, -1));
            MGBeginDrawShadow(int(texture2->tex0));
            CCharacter_ShadowStep(Chara_3);
            CCharacter_DrawShadow(Chara_3);
            MGEndDrawShadow(52);
            sceVu0CopyMatrix(light.address, frame + 0x20);
            sceVu0CopyMatrix(lightcolor.address, frame + 0x60);
            MGSetPLight(light, lightcolor);
            CTextureManager_ReloadTexture(TexManager, 0, titleCharaTex().texSlot[0]);
            CCharacter_Step(Chara_3);
            CCharacter_ClothStep(Chara_3, 0);
            CCharacter_Draw(Chara_3);
        }
        CTextureManager_ReloadTexture(TexManager, 0, 22);
        *Pointer<uint64_t>(frame + 0xa8) = *Pointer<uint64_t>(0x2a22c8);
        return DepthOfField(frame + 0xa8, 2, 32, 0);
    }
}
