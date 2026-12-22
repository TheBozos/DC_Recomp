// The title overlay's data load for its opening (LoadData at 0x1DB5420): the four dancers' packs, the two set
// models, the dancers' places, a model, the effect group with its buffer and the shadow model; and the shadow's draw
// (DrawShadow). The effect buffer and the shadow model left guest RAM for the native world (world.h:
// titleEffectBuffer, titleShadowModel); the group itself (gp - 0x6728) stays, its address is taken.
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kWaitLoading = 0x153f70, kFrameAttr = 0x127d40, kSetAttr = 0x128b50,
                           kInitialize = 0x1399d0, kGetPackFile = 0x13f720, kLoadMDS = 0x1262b0, kLoadMDS2 = 0x1274a0,
                           kModels = 0x1defe40;
        void copy16(const Call &call, uint32_t from, uint32_t to)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(from);
            r[3].ud[0] = sx(to);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
        }
    }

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
            int n2 = i * 4528;
            CCharacter_LoadPackData(n2 + 0x1defee0, w.readBuffer, Pointer<TitleLoadDataFrame>(frame + 0)->packNames[i], 0x1defe00, 0);
            CFrameAttr_construct(frame + 0x40);
            *Pointer<uint8_t>(frame + 0x48) = 0;
            CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n2 + 0x1deff9c)), frame + 0x40, 1, 4);
            Member(CCharacter, motionFrame, uint32_t(n2 + 0x1df01d0)) = Float(10.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n2 + 0x1df01d8)) = *Pointer<uint32_t>(0x2a18f0);
            Member(CCharacter, stepMotion, uint32_t(n2 + 0x1df01e4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n2 + 0x1df01e8)) = 0;
        }
        opChara(g_machine.ram, 1).motionFrame = Float(115.0f).bits;
        for (;;)
        {
            wait_now_loading_vsync();
            CCharacter_Initialize(kSetsChara[int(n)]);
            *Pointer<uint32_t>(kSetsChara[int(n)] + 188) = LoadMDSFile2(GetPackFile2(w.readBuffer, kSetsName[int(n)], 0), kModels, 6, 0, 0);
            CFrameAttr_construct(frame + 0 + kSetsAttr[int(n)]);
            *Pointer<uint8_t>(frame + 0 + kSetsAttr[int(n)] + 8) = 0;
            CFrame_SetAttr(*Pointer<uint32_t>(kSetsChara[int(n)] + 188), frame + 0 + kSetsAttr[int(n)], 1, 4);
            if (n)
                break;
            n = 1;
        }
        *Pointer<Quad>(frame + 0x160) = *Pointer<Quad>(0x1dd6400);
        CFrame_ScaleBoundBox(CFrame_SearchFrame(opChara(g_machine.ram, 7).rootFrame, 0x1dddd28), frame + 0x160);
        InitDancerPos();
        wait_now_loading_vsync();
        titleCloudSky().rootFrame = LoadMDSFile(GetPackFile2(w.readBuffer, 0x1dddd30, 0), 2, 0);
        CCharacter_SetPosition3(0x1e1e4c0, 0.0f, 50.0f, 20.0f);
        w.titleEffectBuffer = CDataAlloc2_1_Alloc(0x1defeb0, 12800);
        CEffectGroup_Initialize(2765000, w.titleEffectBuffer, 50);
        CEffectGroup_Clear(2765000);
        w.titleShadowModel = LoadMDSFile(GetPackFile2(w.readBuffer, 0x1dddd40, 0), 2, 0);
    }
    DC_OVERLAY_WAITS(title, 0x1db5420);
    // void DrawShadow(float x, float height, float z): the ambient light (0x1DD6790's colour) darkened by 10 x the
    // height, nothing when that leaves none, at most opAShade; the shadow model at (x, gp - 0x7C20 (0.05), z),
    // turned (gp - 0x7C1C (1.55), atan2f(x, z), 0) and drawn; the ambient back to 0x251C00's.
    DC_OVERLAY_FUNCTION(title, 0x1db7a80, "DrawShadow__Ffff", void, DrawShadow, (Float x, Float height, Float z))
    {
        Frame<0x30> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1dd6790);
        int n = frame + 0x2c;
        Float f = asFloat(*Pointer<uint32_t>(n)) - 10.0f * height;
        *Pointer<uint32_t>(n) = f.bits;
        if (f > 0.0f)
        {
            Float opAShade = asFloat(w.opAShade);
            if (f > opAShade)
                *Pointer<uint32_t>(n) = opAShade.bits;
            MGSetAmbient(frame + 0x20);
            Float atan2f2 = atan2f(x, z);
            CFrame_SetPosition2(w.titleShadowModel, x, asFloat(*Pointer<uint32_t>(0x2a1bd0)), z);
            CFrame_SetRotation(w.titleShadowModel, asFloat(*Pointer<uint32_t>(0x2a1bd4)), atan2f2, 0.0f);
            MGDraw(w.titleShadowModel);
            MGSetAmbient(2432000);
        }
    }

    // void DataLoad(): the title's data read.
    DC_OVERLAY_FUNCTION(title, 0x1dcb2b0, "DataLoad__Fv", void, DataLoad, ())
    {
        World &w = world();
        if (titleScript().dataLoad != 0xffffffff)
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
                LoadFile(0x1ddffb0, w.readBuffer, 0);
                break;
            case 1:
                LoadFileBG(0x1ddffd0, w.readBuffer, 0);
                break;
            case 2:
                LoadFileBG(0x1ddfff0, w.readBuffer, 0);
                break;
            case 3:
                LoadFileBG(0x1de0010, w.readBuffer, 0);
                break;
            case 4:
                LoadFileBG(0x1de0030, w.readBuffer, 0);
                break;
            case 5:
                LoadFileBG(0x1de0050, w.readBuffer, 0);
                break;
            case 6:
                LoadFileBG(0x1de0070, w.readBuffer, 0);
                break;
            case 7:
                LoadFileBG(0x1de0090, w.readBuffer, 0);
                break;
            case 8:
                LoadFileBG(0x1de00b0, w.readBuffer, 0);
                break;
            default:
                LoadFileBG(0x1de00d0, w.readBuffer, 0);
                break;
            }
        }
        titleScript().dataLoad = -1;
        if (titleScript().initAct != 0xffffffff)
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
        Float f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        *Pointer<uint32_t>(frame + 0x34) = GetPackFile2(world().readBuffer, 0x1de0bc8, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x10);
    }

    // ShisaiShadow(): it calls CTextureManager::ReloadTexture, CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db79b0, "ShisaiShadow__Fv", void, ShisaiShadow, ())
    {
        Frame<0x80> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 6);
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 2).rootFrame, 0x1dddf40), frame + 0x40);
        int n = frame + 0x70;
        int n2 = frame + 0x74;
        int n3 = frame + 0x78;
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 2).rootFrame, 0x1dddf48), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
    }

    // DrawProcI(): it calls CTextureManager::ReloadTexture, CMap::Draw, CCharacter::Step, CCharacter::Draw,
    // sceVu0CopyMatrix, MGSetPLight, CTextureManager::GetTexture, MGBeginDrawShadow and others.
    DC_OVERLAY_FUNCTION(title, 0x1dd14c0, "DrawProcI__Fv", int, DrawProcI, ())
    {
        Frame<0xb0> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CMap_Draw(0x1e1a450);
        if (titleScript().step == 18)
            CMap_Draw(0x1e1af40);
        if (titleScript().actors[1].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[1]));
            CCharacter_Step(0x1df1090);
            CCharacter_Draw(0x1df1090);
        }
        if (titleScript().actors[2].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[2]));
            CCharacter_Step(0x1df2240);
            CCharacter_Draw(0x1df2240);
        }
        if (titleScript().actors[0].on)
        {
            sceVu0CopyMatrix(frame + 0x20, 0x251b80);
            sceVu0CopyMatrix(frame + 0x60, 0x251bc0);
            titleLightMatrix().m10 = *Pointer<uint32_t>(0x2a19c0);
            MGSetPLight(0x251b80, 0x251bc0);
            CTextureManager_ReloadTexture(0x1c75870, 0, 23);
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1de0488, -1));
            MGBeginDrawShadow(int(texture2->tex0));
            CCharacter_ShadowStep(0x1defee0);
            CCharacter_DrawShadow(0x1defee0);
            MGEndDrawShadow(52);
            sceVu0CopyMatrix(0x251b80, frame + 0x20);
            sceVu0CopyMatrix(0x251bc0, frame + 0x60);
            MGSetPLight(0x251b80, 0x251bc0);
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(titleCharaTex().texSlot[0]));
            CCharacter_Step(0x1defee0);
            CCharacter_ClothStep(0x1defee0, 0);
            CCharacter_Draw(0x1defee0);
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int n = frame + 0xa8;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a22c8);
        return DepthOfField(n, 2, 32, 0);
    }
}
