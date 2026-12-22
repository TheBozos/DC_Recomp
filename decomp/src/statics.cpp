// The static initializers of the game's source files (__sinit_<file>.cpp): each constructs its file's global objects
// (the managers, tables and effects declared at file scope) before main, called from the C++ runtime's start-up.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // __sinit_dataset.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x29fe80, "__sinit_dataset.cpp", Pointer<CDataAlloc2>, __sinit_dataset_cpp, ())
    {
        CDataAlloc2_1_construct2(VisualData, -1);
        CDataAlloc2_1_construct2(MotionData, -1);
        CDataAlloc2_1_construct2(TextureData, -1);
        CDataAlloc2_1_construct2(WaterData, -1);
        CDataAlloc2_1_construct2(VariousData, -1);
        CDataAlloc2_1_construct2(ActiveData0, -1);
        CDataAlloc2_1_construct2(ActiveData1, -1);
        dataAllocCount().count = 0;
        return CDataAlloc2_1_construct2(workbuffer, -1);
    }

    // __sinit_mglib.cpp(): it calls __construct_array, CTextureManager::Initialize.
    DC_FUNCTION(0x29ff40, "__sinit_mglib.cpp", int, __sinit_mglib_cpp, ())
    {
        mgWindowRect().height = 0;
        mgWindowRect().width = 0;
        mgWindowRect().y = 0;
        mgWindowRect().x = 0;
        mgRenderInfo().scissor = 0;
        mgRenderInfo().drawFlags = 0;
        mgRenderInfo().scissorForce = 0;
        mgRenderInfo().word31C = 0;
        mgRenderInfo().drawMode = 0;
        mgRenderInfo().word324 = 0;
        mgRenderInfo().fogScale = 0.0f;
        mgRenderInfo().fogOffset = 0.0f;
        mgRenderInfo().fogMin = 0.0f;
        mgRenderInfo().fogMax = 255.0f;
        mgRenderInfo().fogB = -1;
        mgRenderInfo().fogG = -1;
        mgRenderInfo().fogR = -1;
        mgRenderInfo().skyFlag = 0;
        game_construct_array(AddressOf(TexManager, gap000[24]), 0x130f60, 0, 60, 72);
        game_construct_array(AddressOf(TexManager, gap000[4344]), 0x130ef0, 0, 80, 196);
        return CTextureManager_Initialize(TexManager, 16352);
    }

    // __sinit_main.cpp(): it calls CRunScript::CRunScript, CDataAlloc_1_6000_::CDataAlloc_1_6000_,
    // CSaveData::CSaveData, CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x2a0050, "__sinit_main.cpp", int, __sinit_main_cpp, ())
    {
        CRunScript_construct(RunScript);
        CDataAlloc_1_6000_construct(g_SystemMesBuffer);
        CSaveData_construct(save_data);
        return CDataAlloc2_1_construct(mainCDataAlloc2).address;
    }

    // __sinit_nowload.cpp(): it calls CTexture::CTexture.
    DC_FUNCTION(0x2a00b0, "__sinit_nowload.cpp", Pointer<CTexture>, __sinit_nowload_cpp, ())
    {
        CTexture_construct(nl_tex);
        return CTexture_construct(nl_tex2);
    }

    // __sinit_object.cpp(): it calls CFrameAttr::CFrameAttr.
    DC_FUNCTION(0x2a00f0, "__sinit_object.cpp", int, __sinit_object_cpp, ())
    {
        return CFrameAttr_construct(FrameAttr);
    }

    // __sinit_sysmes.cpp(): it calls ClsMes::ClsMes.
    DC_FUNCTION(0x2a0120, "__sinit_sysmes.cpp", Pointer<ClsMes>, __sinit_sysmes_cpp, ())
    {
        return ClsMes_construct(SystemMessage);
    }

    // __sinit_objanime.cpp(): it calls CFireOmni::CFireOmni, CCandleEffect::CCandleEffect.
    DC_FUNCTION(0x2a0150, "__sinit_objanime.cpp", Pointer<CCandleEffect>, __sinit_objanime_cpp, ())
    {
        CFireOmni_construct(Fire);
        return CCandleEffect_construct(Candle);
    }

    // __sinit_ebattle.cpp(): a leaf (no calls).
    DC_FUNCTION(0x2a0190, "__sinit_ebattle.cpp", void, __sinit_ebattle_cpp, ())
    {
        ebDrawRect().h = 0;
        ebDrawRect().w = 0;
        ebDrawRect().y = 0;
        ebDrawRect().x = 0;
        caution().texU = 256;
        caution().texV = 0;
        caution().width = 56;
        caution().height = 56;
    }

    // __sinit_editetc.cpp(): it calls CTexture::CTexture.
    DC_FUNCTION(0x2a01e0, "__sinit_editetc.cpp", Pointer<CTexture>, __sinit_editetc_cpp, ())
    {
        return CTexture_construct(frame_image_tex);
    }

    // __sinit_editloop.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CEffectGroup::Initialize, CWind::CWind,
    // ClsMes::ClsMes, __construct_array, CObject::CObject, CTextureAnime::CTextureAnime, CRunEffect::CRunEffect and
    // others.
    DC_FUNCTION(0x2a0210, "__sinit_editloop.cpp", Pointer<CDataAlloc2>, __sinit_editloop_cpp, ())
    {
        CDataAlloc2_1_construct2(EdInteriorBuffer, -1);
        CDataAlloc2_1_construct2(EdNPCBuffer, -1);
        CDataAlloc2_1_construct2(EdVillagerBuffer, -1);
        CDataAlloc2_1_construct2(EdEventBuffer, -1);
        CDataAlloc2_1_construct2(EdEventExBuffer, -1);
        CDataAlloc2_1_construct2(EdMesBuffer, -1);
        CDataAlloc2_1_construct2(EdScriptBuffer, -1);
        CDataAlloc2_1_construct2(EdExtMessBuffer, -1);
        CDataAlloc2_1_construct2(EdWorkBuffer, -1);
        CDataAlloc2_1_construct2(EdMenuBuffer, -1);
        CEffectGroup_Initialize(EdEffectGroup, 0, 0);
        CWind_construct(EdWind);
        ClsMes_construct(EditMes1);
        ClsMes_construct(EditMes2);
        ClsMes_construct(EditEventMes1);
        ClsMes_construct(EditEventMes2);
        ClsMes_construct(EditNameMes);
        ClsMes_construct(EditSystemMes);
        ClsMes_construct(EditHelpMes);
        game_construct_array(EdVillager, 0x156a70, 0, 5280, 10);
        CDataAlloc2_1_construct2(EPartsInfoBuff, -1);
        CObject_construct2(MainChara, 1.0f);
        townMainChara().chara.vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(MainChara, chara.texAnime), 0, 0);
        game_construct_array(AddressOf(MainChara, chara.gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(MainChara, chara.gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(MainChara, chara.pointLights[0]), 0x156b60, 0, 48, 2);
        townMainChara().chara.vtable->initialize(MainChara);
        townMainChara().chara.vtable = CMainCharaVtable.as<CCharacterVtbl>();
        townMainChara().chara.vtable->initialize(MainChara);
        CRunEffect_construct(RunEffect);
        game_register_global_object(CCameraFollow_construct(MainCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d34530);
        game_register_global_object(CCameraFollow_construct(EditCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d34830);
        game_register_global_object(CCameraFollow_construct(IntroCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d34b30);
        game_register_global_object(CCameraFollow_construct(TalkCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d34e30);
        game_register_global_object(CCameraFollow_construct(EventCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d35130);
        game_register_global_object(CCameraFollow_construct(ViewCamera, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d35430);
        game_construct_array(g_SystemEffect, 0x183760, 0, 64, 8);
        CFrameVu1_construct(ecursorframe);
        CTextureAnime_construct2(TexAnime, 0, 0);
        game_construct_array(TexAnimeData, 0x1670a0, 0, 88, 64);
        game_construct_array(CharaTexAnimeData, 0x1670a0, 0, 88, 128);
        CDataAlloc2_1_construct2(DataBuffer_2, -1);
        CDataAlloc2_1_construct2(CharaBuffer, -1);
        CDataAlloc2_1_construct2(InteriorBuffer, -1);
        return CDataAlloc2_1_construct2(EtcDataBuffer, -1);
    }

    // __sinit_editloop3.cpp(): it calls __construct_array, CObject::CObject, CTextureAnime::CTextureAnime,
    // CCamera::CCamera, __register_global_object, CRunScript::CRunScript.
    DC_FUNCTION(0x2a0750, "__sinit_editloop3.cpp", Pointer<CRunScript>, __sinit_editloop3_cpp, ())
    {
        game_construct_array(g_Sprite, 0x199f50, 0, 136, 16);
        game_construct_array(obj_anime, 0x165cb0, 0, 144, 16);
        game_construct_array(g_ActSeq, 0x154b80, 0, 208, 10);
        game_construct_array(anime_data, 0x1670a0, 0, 88, 320);
        spriteTable().entries = nullptr;
        spriteTable().count = 0;
        spriteTableBack().entries = nullptr;
        spriteTableBack().count = 0;
        CObject_construct2(SceneData, 1.0f);
        sceneData().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(SceneData, texAnime), 0, 0);
        game_construct_array(AddressOf(SceneData, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(SceneData, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(SceneData, pointLights[0]), 0x156b60, 0, 48, 2);
        sceneData().vtable->initialize(SceneData);
        game_register_global_object(CCamera_construct(DmmyCamera, 4.0f).address, 0x124770, 0x1d4a160);
        CRunScript_construct(g_EdEventScript);
        return CRunScript_construct(SystemEventScript);
    }

    // __sinit_edit_in.cpp(): it calls CTextureAnime::CTextureAnime, __construct_array, CFireOmni::CFireOmni,
    // CWater::CWater, CCameraFollow::CCameraFollow, __register_global_object, CCamera::CCamera.
    DC_FUNCTION(0x2a0930, "__sinit_edit_in.cpp", int, __sinit_edit_in_cpp, ())
    {
        CTextureAnime_construct2(TexAnime_2, 0, 0);
        game_construct_array(TexAnimeData_2, 0x1670a0, 0, 88, 64);
        CFireOmni_construct(Fire_2);
        game_construct_array(InteriorParts, 0x19a960, 0, 672, 10);
        game_construct_array(MotionParts_2, 0x143530, 0, 4528, 4);
        CWater_construct(AddressOf(Water, water));
        game_register_global_object(CCameraFollow_construct(MainCamera_2, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d53aa0);
        game_register_global_object(CCameraFollow_construct(TalkCamera_2, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d53da0);
        game_register_global_object(CCameraFollow_construct(EventCamera_2, 60.0f, 20.0f, 0.0f, 4.0f).address, 0x124c80, 0x1d540a0);
        game_register_global_object(CCamera_construct(ViewCamera_2, 4.0f).address, 0x124770, 0x1d543a0);
        return game_register_global_object(CCamera_construct(ExitCamera, 4.0f).address, 0x124770, 0x1d54670);
    }

    // __sinit_fishing.cpp(): it calls CFrameVu1::CFrameVu1, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_FUNCTION(0x2a0b30, "__sinit_fishing.cpp", int, __sinit_fishing_cpp, ())
    {
        CFrameVu1_construct(UkiFrameTop);
        CObject_construct2(Rod, 1.0f);
        townRod().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Rod, texAnime), 0, 0);
        game_construct_array(AddressOf(Rod, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Rod, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Rod, pointLights[0]), 0x156b60, 0, 48, 2);
        return callAt<int>(townRod().vtable->initialize, Rod);
    }

    // __sinit_dbgimp.cpp(): it calls __construct_array.
    DC_FUNCTION(0x2a0c20, "__sinit_dbgimp.cpp", int, __sinit_dbgimp_cpp, ())
    {
        return game_construct_array(FrameObjAnim, 0x165cb0, 0, 144, 48);
    }

    // __sinit_monstor.cpp(): it calls __construct_array.
    DC_FUNCTION(0x2a0c60, "__sinit_monstor.cpp", int, __sinit_monstor_cpp, ())
    {
        return game_construct_array(MonsterTexAnim, 0x1670a0, 0, 88, 320);
    }

    // __sinit_chargeshop.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x2a0ca0, "__sinit_chargeshop.cpp", Pointer<CDataAlloc2>, __sinit_chargeshop_cpp, ())
    {
        CDataAlloc2_1_construct2(ShopCashBuffer, -1);
        return CDataAlloc2_1_construct2(ShopCashBuffer2, -1);
    }

    // __sinit_dngmenu.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_FUNCTION(0x2a0ce0, "__sinit_dngmenu.cpp", int, __sinit_dngmenu_cpp, ())
    {
        CDataAlloc2_1_construct2(MenuExCashBuffer, -1);
        CObject_construct2(MenuCharaFrame, 1.0f);
        menuCharaFrame().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(MenuCharaFrame, texAnime), 0, 0);
        game_construct_array(AddressOf(MenuCharaFrame, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(MenuCharaFrame, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(MenuCharaFrame, pointLights[0]), 0x156b60, 0, 48, 2);
        menuCharaFrame().vtable->initialize(MenuCharaFrame);
        return game_construct_array(DngWeaponFrm, 0x143530, 0, 4528, 12);
    }

    // __sinit_menuetc.cpp(): it calls CCamera::CCamera, __register_global_object, ClsMes::ClsMes.
    DC_FUNCTION(0x2a0e00, "__sinit_menuetc.cpp", Pointer<ClsMes>, __sinit_menuetc_cpp, ())
    {
        game_register_global_object(CCamera_construct(MenuCamera, 4.0f).address, 0x124770, 0x1da08c0);
        ClsMes_construct(CommonMenuMes1);
        ClsMes_construct(CommonMenuMes2);
        ClsMes_construct(CommonMenuMes3);
        Pointer<ClsMes> construct = ClsMes_construct(AtoraNameMes);
        menuDispRc().x = 0;
        menuDispRc().y = 0;
        menuDispRc().w = 640;
        menuDispRc().h = 448;
        return construct;
    }

    // __sinit_menuetc2.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x2a0ec0, "__sinit_menuetc2.cpp", Pointer<CDataAlloc2>, __sinit_menuetc2_cpp, ())
    {
        return CDataAlloc2_1_construct2(MenuItemCashBuffer, -1);
    }

    // __sinit_menuetc4.cpp(): it calls ClsMes::ClsMes.
    DC_FUNCTION(0x2a0ef0, "__sinit_menuetc4.cpp", Pointer<ClsMes>, __sinit_menuetc4_cpp, ())
    {
        return ClsMes_construct(EastKingMsgCls);
    }

    // __sinit_m_effect.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_FUNCTION(0x2a0f20, "__sinit_m_effect.cpp", int, __sinit_m_effect_cpp, ())
    {
        CDataAlloc2_1_construct2(MenuEffectCashBuffer, -1);
        CObject_construct2(AddressOf(g_MenuWepLevelUp, gap000[288]), 1.0f);
        menuWepLevelUp().objectTable = CCharacterVtable.as<int>();
        CTextureAnime_construct2(AddressOf(g_MenuWepLevelUp, gap1C4[56]), 0, 0);
        game_construct_array(AddressOf(g_MenuWepLevelUp, gap1C4[892]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(g_MenuWepLevelUp, gap1C4[1916]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(g_MenuWepLevelUp, gapD94[140]), 0x156b60, 0, 48, 2);
        return callAt<int>(menuWepLevelUp().objectTable[49], AddressOf(g_MenuWepLevelUp, gap000[288]));
    }
}
