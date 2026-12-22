// The overlays' static initializers (__sinit_<file>.cpp): each constructs its file's global objects (the cameras, the
// message windows, the effect groups, the data allocators, the texture and model records) as the overlay is loaded. The
// title overlay has six (the opening's, its four scenes', the rush movie's), the dungeon's one (the game loop's).
// Their objects stay in guest RAM: their addresses are passed to the constructors.
#include "dc/decomp/ps2float.h"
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

    // __sinit_opening.cpp(): it calls __construct_array, __ct__14CDataAlloc2<1>Fi, __ct__13CCameraFollowFffff,
    // __register_global_object, __ct__6ClsMesFv.
    DC_OVERLAY_FUNCTION(title, 0x1de0f80, "__sinit_opening.cpp", int, __sinit_opening_cpp, ())
    {
        game_construct_array(CharaDataBuffer, 0x143820, 0, 16, 7);
        CDataAlloc2_1_construct2(DummyBuffer, -1);
        game_construct_array(PassDataBuffer, 0x143820, 0, 16, 3);
        CDataAlloc2_1_construct2(MapDataBuffer, -1);
        CDataAlloc2_1_construct2(WaterBuffer, -1);
        CDataAlloc2_1_construct2(g_testBuffer, -1);
        game_construct_array(Chara_3, 0x143530, 0, 4528, 23);
        game_register_global_object(CCameraFollow_construct(OP_MainCamera, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1e095c8);
        game_construct_array(Cam, 0x143530, 0, 4528, 3);
        return ClsMes_construct(Mes1);
    }

    // __sinit_op_a.cpp(): it calls __construct_array, Initialize__4CMapFv, __ct__9CFireOmniFv, __ct__7CObjectFf,
    // __ct__13CTextureAnimeFP13CTexAnimeDatai, Initialize__12CEffectGroupFP7CEffecti.
    DC_OVERLAY_FUNCTION(title, 0x1de10d0, "__sinit_op_a.cpp", int, __sinit_op_a_cpp, ())
    {
        game_construct_array(OP_BuildingMap, 0x143410, 0, 24, 16);
        game_construct_array(AddressOf(OP_BuildingMap, objects[0]), 0x157970, 0, 240, 10);
        CMap_Initialize(OP_BuildingMap);
        game_construct_array(OP_BuildingMap2, 0x143410, 0, 24, 16);
        game_construct_array(AddressOf(OP_BuildingMap2, objects[0]), 0x157970, 0, 240, 10);
        CMap_Initialize(OP_BuildingMap2);
        game_construct_array(OP_GroundMap, 0x143410, 0, 24, 16);
        game_construct_array(AddressOf(OP_GroundMap, objects[0]), 0x157970, 0, 240, 10);
        CMap_Initialize(OP_GroundMap);
        game_construct_array(OP_AnimeSeq, 0x165cb0, 0, 144, 32);
        CFireOmni_construct(g_CFire);
        CObject_construct2(Cloud, 1.0f);
        titleCloudSky().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Cloud, texAnime), 0, 0);
        game_construct_array(AddressOf(Cloud, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Cloud, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Cloud, pointLights[0]), 0x156b60, 0, 48, 2);
        int n = callAt<int>(Cloud->vtable->initialize, Cloud);
        CEffectGroup_Initialize(Smoke, 0, 0);
        return n;
    }

    // __sinit_op_b.cpp(): it calls __construct_array, __ct__9CFireOmniFv, __ct__7CObjectFf,
    // __ct__13CTextureAnimeFP13CTexAnimeDatai, __ct__13OBJ_ANIME_SEQFv, __ct__5CWindFv, __ct__10CMapObjectFv.
    DC_OVERLAY_FUNCTION(title, 0x1de1300, "__sinit_op_b.cpp", int, __sinit_op_b_cpp, ())
    {
        game_construct_array(OP_NornMapObj, 0x157970, 0, 240, 76);
        game_construct_array(OP_NornMapObj2, 0x157970, 0, 240, 87);
        CFireOmni_construct(g_CFire_2);
        CObject_construct2(Komono, 1.0f);
        opKomono().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Komono, texAnime), 0, 0);
        game_construct_array(AddressOf(Komono, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Komono, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Komono, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(Komono->vtable->initialize, Komono);
        OBJ_ANIME_SEQ_construct(Door);
        game_construct_array(Fuusya, 0x165cb0, 0, 144, 2);
        CWind_construct(Wind);
        game_construct_array(Taimatsu, 0x165cb0, 0, 144, 12);
        return CMapObject_construct(OP_ToanMapObj);
    }

    // __sinit_op_c.cpp(): it calls __ct__9CFireOmniFv, __construct_array, __ct__5CWindFv, __ct__6CWaterFv,
    // Initialize__12CEffectGroupFP7CEffecti.
    DC_OVERLAY_FUNCTION(title, 0x1de14b0, "__sinit_op_c.cpp", int, __sinit_op_c_cpp, ())
    {
        CFireOmni_construct(g_CFire_3);
        game_construct_array(Fuusya_2, 0x165cb0, 0, 144, 2);
        CWind_construct(Wind_2);
        game_construct_array(Taimatsu_2, 0x165cb0, 0, 144, 12);
        CWater_construct(Water_2);
        game_construct_array(OP_NornMapObj3, 0x157970, 0, 240, 4);
        game_construct_array(CBomb, 0x143460, 0, 288, 3);
        CEffectGroup_Initialize(Smoke_2, 0, 0);
        return game_construct_array(CBeem, 0x1434c0, 0, 1728, 3);
    }

    // __sinit_op_d.cpp(): it calls __ct__5CWindFv, __ct__7CObjectFf, __ct__13CTextureAnimeFP13CTexAnimeDatai,
    // __construct_array.
    DC_OVERLAY_FUNCTION(title, 0x1de15c0, "__sinit_op_d.cpp", int, __sinit_op_d_cpp, ())
    {
        CWind_construct(Wind_3);
        CObject_construct2(Effect, 1.0f);
        titleEffect().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Effect, texAnime), 0, 0);
        game_construct_array(AddressOf(Effect, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Effect, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Effect, pointLights[0]), 0x156b60, 0, 48, 2);
        int n = callAt<int>(Effect->vtable->initialize, Effect);
        int i = 0;
        for (;;)
        {
            if (i >= 20)
            {
                seireiKing().ripple128 = 128.0f;
                return n;
            }
            loopTurned();
            *Pointer<uint32_t>(AddressOf(g_SeireiKing, gap000[i * 4 + 320]).address) = 0 - i;
            *Pointer<uint32_t>(AddressOf(g_SeireiKing, gap000[i * 4 + 400]).address) = (128.0f - 6.4f * Float(i)).bits;
            i++;
        }
    }

    // __sinit_rushmovi.cpp(): it calls __ct__13CCameraFollowFffff, __register_global_object, __ct__9CFireOmniFv,
    // __ct__5CWindFv, __ct__6CWaterFv, __ct__14CDataAlloc2<1>Fi, __construct_array, __ct__10CRunEffectFv.
    DC_OVERLAY_FUNCTION(title, 0x1de1720, "__sinit_rushmovi.cpp", int, __sinit_rushmovi_cpp, ())
    {
        game_register_global_object(CCameraFollow_construct(MainCamera_4, 20.0f, 15.0f, 0.0f, 8.0f), 0x124c80, 0x1e2e670);
        CFireOmni_construct(g_CFire_4);
        CWind_construct(Wind_4);
        CWater_construct(Water_3);
        CDataAlloc2_1_construct2(CharaDataBuffer_2, -1);
        game_construct_array(Cam_2, 0x143530, 0, 4528, 4);
        CDataAlloc2_1_construct2(PathDataBuffer, -1);
        CDataAlloc2_1_construct2(WaterBuffer_2, -1);
        CDataAlloc2_1_construct2(DummyDataBuffer, -1);
        game_construct_array(TexAnimeData_3, 0x1670a0, 0, 88, 30);
        return CRunEffect_construct(CRunFx);
    }

    // __sinit_gameloop.cpp(): it calls __ct__13CCameraFollowFffff, __register_global_object, __ct__9CFireOmniFv,
    // __ct__6CWaterFv, __construct_array, __ct__7CObjectFf, __ct__13CTextureAnimeFP13CTexAnimeDatai,
    // __ct__10CRunEffectFv, __ct__5CWindFv, __ct__6ClsMesFv, __ct__14CDataAlloc2<1>Fi.
    DC_OVERLAY_FUNCTION(dun, 0x1dc3580, "__sinit_gameloop.cpp", int, __sinit_gameloop_cpp, ())
    {
        game_register_global_object(CCameraFollow_construct(MainCamera_3, 20.0f, 15.0f, 0.0f, 8.0f), 0x124c80, 0x1dc45d0);
        game_register_global_object(CCameraFollow_construct(SubCamera, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1dc48d0);
        CFireOmni_construct(AddressOf(MainDungeonMap, gap048[8]));
        CWater_construct(AddressOf(MainDungeonMap, gap080[16]));
        game_construct_array(AddressOf(MainDungeonMap, npcs[0]), 0x143500, 0, 4912, 4);
        CFireOmni_construct(AddressOf(UraDungeonMap, gap048[8]));
        CWater_construct(AddressOf(UraDungeonMap, gap080[16]));
        game_construct_array(0x1de14e0, 0x143500, 0, 4912, 4);
        game_construct_array(g_DranMapField, 0x143530, 0, 4528, 12);
        game_construct_array(AddressOf(MainMonstorUnit, baseModels[0]), 0x143530, 0, 4528, 27);
        game_construct_array(AddressOf(g_argValBuff_2 + 96, values[24]), 0x143530, 0, 4528, 48);
        game_construct_array(Cam_2 + 1, 0x23d940, 0, 72, 16);
        game_construct_array(MasekiEffect, 0x143680, 0, 41312, 5);
        CObject_construct2(AddressOf(CharaMainEffect, chara), 1.0f);
        charaMainEffect().chara.vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(CharaMainEffect, chara.texAnime), 0, 0);
        game_construct_array(AddressOf(CharaMainEffect, chara.gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaMainEffect, chara.gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaMainEffect, chara.pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(CharaMainEffect->chara.vtable->initialize, AddressOf(CharaMainEffect, chara));
        game_construct_array(AddressOf(CharaMainEffect, charas[0]), 0x143530, 0, 4528, 8);
        CObject_construct2(AddressOf(CharaMainEffectCrash, chara), 1.0f);
        charaMainEffectCrash().chara.vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(CharaMainEffectCrash, chara.texAnime), 0, 0);
        game_construct_array(AddressOf(CharaMainEffectCrash, chara.gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaMainEffectCrash, chara.gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaMainEffectCrash, chara.pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(CharaMainEffectCrash->chara.vtable->initialize, AddressOf(CharaMainEffectCrash, chara));
        game_construct_array(AddressOf(CharaMainEffectCrash, charas[0]), 0x143530, 0, 4528, 8);
        CObject_construct2(CharaMain, 1.0f);
        charaMain().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(CharaMain, texAnime), 0, 0);
        game_construct_array(AddressOf(CharaMain, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaMain, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaMain, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(CharaMain->vtable->initialize, CharaMain);
        CObject_construct2(CharaHand, 1.0f);
        charaHand().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(CharaHand, texAnime), 0, 0);
        game_construct_array(AddressOf(CharaHand, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaHand, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CharaHand, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(CharaHand->vtable->initialize, CharaHand);
        CObject_construct2(MainWeapon, 1.0f);
        mainWeapon().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(MainWeapon, texAnime), 0, 0);
        game_construct_array(AddressOf(MainWeapon, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(MainWeapon, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(MainWeapon, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(MainWeapon->vtable->initialize, MainWeapon);
        CObject_construct2(DefaultWeapon, 1.0f);
        dunDefaultWeapon().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(DefaultWeapon, texAnime), 0, 0);
        game_construct_array(AddressOf(DefaultWeapon, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(DefaultWeapon, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(DefaultWeapon, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(DefaultWeapon->vtable->initialize, DefaultWeapon);
        CObject_construct2(CrashWeapon, 1.0f);
        crashWeapon().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(CrashWeapon, texAnime), 0, 0);
        game_construct_array(AddressOf(CrashWeapon, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CrashWeapon, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(CrashWeapon, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(CrashWeapon->vtable->initialize, CrashWeapon);
        game_construct_array(NPCUnit, 0x156a70, 0, 5280, 6);
        CObject_construct2(Water_Splash, 1.0f);
        waterSplash().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Water_Splash, texAnime), 0, 0);
        game_construct_array(AddressOf(Water_Splash, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Water_Splash, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Water_Splash, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(Water_Splash->vtable->initialize, Water_Splash);
        CObject_construct2(Trap_Circle, 1.0f);
        trapCircle().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(Trap_Circle, texAnime), 0, 0);
        game_construct_array(AddressOf(Trap_Circle, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Trap_Circle, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(Trap_Circle, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(Trap_Circle->vtable->initialize, Trap_Circle);
        game_construct_array(Trap_Circle_TexAnim, 0x1670a0, 0, 88, 16);
        CObject_construct2(EscapeEffect, 1.0f);
        escapeEffect().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(EscapeEffect, texAnime), 0, 0);
        game_construct_array(AddressOf(EscapeEffect, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(EscapeEffect, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(EscapeEffect, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(EscapeEffect->vtable->initialize, EscapeEffect);
        CObject_construct2(NewChangeFx, 1.0f);
        newChangeFx().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(NewChangeFx, texAnime), 0, 0);
        game_construct_array(AddressOf(NewChangeFx, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(NewChangeFx, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(NewChangeFx, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(NewChangeFx->vtable->initialize, NewChangeFx);
        CObject_construct2(g_shortAtraEffect, 1.0f);
        shortAtraEffect().vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(g_shortAtraEffect, texAnime), 0, 0);
        game_construct_array(AddressOf(g_shortAtraEffect, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(g_shortAtraEffect, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(g_shortAtraEffect, pointLights[0]), 0x156b60, 0, 48, 2);
        callAt<void>(g_shortAtraEffect->vtable->initialize, g_shortAtraEffect);
        CRunEffect_construct(CRunFx_2);
        CWind_construct(kaze);
        ClsMes_construct(DngMes1);
        ClsMes_construct(DngMes2);
        ClsMes_construct(DngMesStb);
        ClsMes_construct(BtEventMes0);
        ClsMes_construct(BtEventMes1);
        CObject_construct2(WeaponCrashEffect, 1.0f);
        weaponCrashEffect().vtable = CHitMarkVtable.address;
        game_construct_array(HitMark, 0x1436e0, 0, 1632, 16);
        game_construct_array(AddressOf(g_mainItemModel, frames[0]), 0x12a1c0, 0, 608, 16);
        game_construct_array(ShotEffect, 0x143680, 0, 41312, 5);
        CTextureAnime_construct2(BtTexAnime, 0, 0);
        game_construct_array(BtTexAnimeData, 0x1670a0, 0, 88, 96);
        game_construct_array(BtNPCTexAnimeData, 0x1670a0, 0, 88, 128);
        game_construct_array(CharaMainTexAnim, 0x1670a0, 0, 88, 64);
        CDataAlloc2_1_construct2(MainModelBuffer, -1);
        CDataAlloc2_1_construct2(MapModelBuffer, -1);
        CDataAlloc2_1_construct2(CharaModelBuffer, -1);
        CDataAlloc2_1_construct2(WeaponModelBuffer, -1);
        CDataAlloc2_1_construct2(WEffectModelBuffer, -1);
        CDataAlloc2_1_construct2(MasekiModelBuffer, -1);
        CDataAlloc2_1_construct2(BtMesBuffer, -1);
        CDataAlloc2_1_construct2(BtSteebMesBuffer, -1);
        CDataAlloc2_1_construct2(BtStartLogoBuffer, -1);
        CDataAlloc2_1_construct2(MonstorModelBuffer, -1);
        game_construct_array(MonstorScriptBuffer, 0x143820, 0, 16, 16);
        game_construct_array(BtItemCashArea, 0x143820, 0, 16, 6);
        CDataAlloc2_1_construct2(BtScriptWorkBuffer, -1);
        CDataAlloc2_1_construct2(BtCashBuffer, -1);
        CDataAlloc2_1_construct2(BtScriptBuffer, -1);
        return CDataAlloc2_1_construct2(BtSystemScriptFileBuffer, -1);
    }
}
