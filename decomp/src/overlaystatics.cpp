// The overlays' static initializers (__sinit_<file>.cpp): each constructs its file's global objects (the cameras, the
// message windows, the effect groups, the data allocators, the texture and model records) as the overlay is loaded. The
// title overlay has six (the opening's, its four scenes', the rush movie's), the dungeon's one (the game loop's).
// Their objects stay in guest RAM: their addresses are passed to the constructors.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
    }

    // __sinit_opening.cpp(): it calls __construct_array, __ct__14CDataAlloc2<1>Fi, __ct__13CCameraFollowFffff,
    // __register_global_object, __ct__6ClsMesFv.
    DC_OVERLAY_FUNCTION(title, 0x1de0f80, "__sinit_opening.cpp", int, __sinit_opening_cpp, ())
    {
        game_construct_array(0x1defe00, 0x143820, 0, 16, 7);
        CDataAlloc2_1_construct2(0x1defe70, -1);
        game_construct_array(0x1defe80, 0x143820, 0, 16, 3);
        CDataAlloc2_1_construct2(0x1defeb0, -1);
        CDataAlloc2_1_construct2(0x1defec0, -1);
        CDataAlloc2_1_construct2(0x1defed0, -1);
        game_construct_array(0x1defee0, 0x143530, 0, 4528, 23);
        game_register_global_object(CCameraFollow_construct(0x1e095e0, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1e095c8);
        game_construct_array(0x1e098d0, 0x143530, 0, 4528, 3);
        return ClsMes_construct(0x1e0cdf0);
    }

    // __sinit_op_a.cpp(): it calls __construct_array, Initialize__4CMapFv, __ct__9CFireOmniFv, __ct__7CObjectFf,
    // __ct__13CTextureAnimeFP13CTexAnimeDatai, Initialize__12CEffectGroupFP7CEffecti.
    DC_OVERLAY_FUNCTION(title, 0x1de10d0, "__sinit_op_a.cpp", int, __sinit_op_a_cpp, ())
    {
        game_construct_array(0x1e1a450, 0x143410, 0, 24, 16);
        game_construct_array(0x1e1a5d0, 0x157970, 0, 240, 10);
        CMap_Initialize(0x1e1a450);
        game_construct_array(0x1e1af40, 0x143410, 0, 24, 16);
        game_construct_array(0x1e1b0c0, 0x157970, 0, 240, 10);
        CMap_Initialize(0x1e1af40);
        game_construct_array(0x1e1ba30, 0x143410, 0, 24, 16);
        game_construct_array(0x1e1bbb0, 0x157970, 0, 240, 10);
        CMap_Initialize(0x1e1ba30);
        game_construct_array(0x1e1c520, 0x165cb0, 0, 144, 32);
        CFireOmni_construct(0x1e1e020);
        CObject_construct2(0x1e1e4c0, 1.0f);
        titleCloudSky().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e1e59c, 0, 0);
        game_construct_array(0x1e1e8e0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e1ece0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e1f1c0, 0x156b60, 0, 48, 2);
        int n = callAt<int>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1e1e560))->initialize, int(0x1e1e4c0));
        CEffectGroup_Initialize(2765000, 0, 0);
        return n;
    }

    // __sinit_op_b.cpp(): it calls __construct_array, __ct__9CFireOmniFv, __ct__7CObjectFf,
    // __ct__13CTextureAnimeFP13CTexAnimeDatai, __ct__13OBJ_ANIME_SEQFv, __ct__5CWindFv, __ct__10CMapObjectFv.
    DC_OVERLAY_FUNCTION(title, 0x1de1300, "__sinit_op_b.cpp", int, __sinit_op_b_cpp, ())
    {
        game_construct_array(0x1e1f6b0, 0x157970, 0, 240, 76);
        game_construct_array(0x1e23df0, 0x157970, 0, 240, 87);
        CFireOmni_construct(0x1e28f80);
        CObject_construct2(0x1e28fc0, 1.0f);
        opKomono().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e2909c, 0, 0);
        game_construct_array(0x1e293e0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e297e0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e29cc0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1e29060))->initialize, int(0x1e28fc0));
        OBJ_ANIME_SEQ_construct(0x1e2a170);
        game_construct_array(0x1e2a200, 0x165cb0, 0, 144, 2);
        CWind_construct(0x1e2a320);
        game_construct_array(0x1e2a380, 0x165cb0, 0, 144, 12);
        return CMapObject_construct(0x1e2aa40);
    }

    // __sinit_op_c.cpp(): it calls __ct__9CFireOmniFv, __construct_array, __ct__5CWindFv, __ct__6CWaterFv,
    // Initialize__12CEffectGroupFP7CEffecti.
    DC_OVERLAY_FUNCTION(title, 0x1de14b0, "__sinit_op_c.cpp", int, __sinit_op_c_cpp, ())
    {
        CFireOmni_construct(0x1e2ab30);
        game_construct_array(0x1e2ab70, 0x165cb0, 0, 144, 2);
        CWind_construct(0x1e2ac90);
        game_construct_array(0x1e2acf0, 0x165cb0, 0, 144, 12);
        CWater_construct(0x1e2b3b0);
        game_construct_array(0x1e2b6d0, 0x157970, 0, 240, 4);
        game_construct_array(0x1e2ba90, 0x143460, 0, 288, 3);
        CEffectGroup_Initialize(0x2a31d8, 0, 0);
        return game_construct_array(0x1e2bdf0, 0x1434c0, 0, 1728, 3);
    }

    // __sinit_op_d.cpp(): it calls __ct__5CWindFv, __ct__7CObjectFf, __ct__13CTextureAnimeFP13CTexAnimeDatai,
    // __construct_array.
    DC_OVERLAY_FUNCTION(title, 0x1de15c0, "__sinit_op_d.cpp", int, __sinit_op_d_cpp, ())
    {
        CWind_construct(0x1e2d280);
        CObject_construct2(0x1e2d2e0, 1.0f);
        titleEffect().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e2d3bc, 0, 0);
        game_construct_array(0x1e2d700, 0x143610, 0, 128, 8);
        game_construct_array(0x1e2db00, 0x143610, 0, 128, 8);
        game_construct_array(0x1e2dfe0, 0x156b60, 0, 48, 2);
        int n = callAt<int>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1e2d380))->initialize, int(0x1e2d2e0));
        int i = 0;
        for (;;)
        {
            if (i >= 20)
            {
                seireiKing().ripple128 = 0x43000000;
                return n;
            }
            loopTurned();
            int n2 = i << 2;
            *Pointer<uint32_t>(n2 + 0x1e2e5d0) = 0 - i;
            *Pointer<uint32_t>(n2 + 0x1e2e620) = (128.0f - asFloat(*Pointer<uint32_t>(0x2a1b74)) * Float(i)).bits;
            i++;
        }
    }

    // __sinit_rushmovi.cpp(): it calls __ct__13CCameraFollowFffff, __register_global_object, __ct__9CFireOmniFv,
    // __ct__5CWindFv, __ct__6CWaterFv, __ct__14CDataAlloc2<1>Fi, __construct_array, __ct__10CRunEffectFv.
    DC_OVERLAY_FUNCTION(title, 0x1de1720, "__sinit_rushmovi.cpp", int, __sinit_rushmovi_cpp, ())
    {
        game_register_global_object(CCameraFollow_construct(0x1e2e680, 20.0f, 15.0f, 0.0f, 8.0f), 0x124c80, 0x1e2e670);
        CFireOmni_construct(0x1e2e980);
        CWind_construct(0x1e3ccc0);
        CWater_construct(0x1e3ccf0);
        CDataAlloc2_1_construct2(0x1e3d020, -1);
        game_construct_array(0x1e4c3f0, 0x143530, 0, 4528, 4);
        CDataAlloc2_1_construct2(0x1e50ac0, -1);
        CDataAlloc2_1_construct2(0x1e50ad0, -1);
        CDataAlloc2_1_construct2(0x1e50ae0, -1);
        game_construct_array(0x1e50af0, 0x1670a0, 0, 88, 30);
        return CRunEffect_construct(0x1e51540);
    }

    // __sinit_gameloop.cpp(): it calls __ct__13CCameraFollowFffff, __register_global_object, __ct__9CFireOmniFv,
    // __ct__6CWaterFv, __construct_array, __ct__7CObjectFf, __ct__13CTextureAnimeFP13CTexAnimeDatai,
    // __ct__10CRunEffectFv, __ct__5CWindFv, __ct__6ClsMesFv, __ct__14CDataAlloc2<1>Fi.
    DC_OVERLAY_FUNCTION(dun, 0x1dc3580, "__sinit_gameloop.cpp", int, __sinit_gameloop_cpp, ())
    {
        game_register_global_object(CCameraFollow_construct(0x1dc45e0, 20.0f, 15.0f, 0.0f, 8.0f), 0x124c80, 0x1dc45d0);
        game_register_global_object(CCameraFollow_construct(0x1dc48e0, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1dc48d0);
        CFireOmni_construct(0x1dc4c30);
        CWater_construct(0x1dc4c70);
        game_construct_array(0x1dd09d0, 0x143500, 0, 4912, 4);
        CFireOmni_construct(0x1dd5740);
        CWater_construct(0x1dd5780);
        game_construct_array(0x1de14e0, 0x143500, 0, 4912, 4);
        game_construct_array(0x1de6200, 0x143530, 0, 4528, 12);
        game_construct_array(0x1df8870, 0x143530, 0, 4528, 27);
        game_construct_array(0x1e184a0, 0x143530, 0, 4528, 48);
        game_construct_array(0x1e4d5a0, 0x23d940, 0, 72, 16);
        game_construct_array(0x1e5b380, 0x143680, 0, 41312, 5);
        CObject_construct2(0x1e8da70, 1.0f);
        charaMainEffect().chara.vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e8db4c, 0, 0);
        game_construct_array(0x1e8de90, 0x143610, 0, 128, 8);
        game_construct_array(0x1e8e290, 0x143610, 0, 128, 8);
        game_construct_array(0x1e8e770, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CShotEffect, chara.vtable, 0x1e8db10))->initialize, int(0x1e8da70));
        game_construct_array(0x1e8ec20, 0x143530, 0, 4528, 8);
        CObject_construct2(0x1e97bd0, 1.0f);
        charaMainEffectCrash().chara.vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1e97cac, 0, 0);
        game_construct_array(0x1e97ff0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e983f0, 0x143610, 0, 128, 8);
        game_construct_array(0x1e988d0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CShotEffect, chara.vtable, 0x1e97c70))->initialize, int(0x1e97bd0));
        game_construct_array(0x1e98d80, 0x143530, 0, 4528, 8);
        CObject_construct2(0x1ea1d20, 1.0f);
        charaMain().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1ea1dfc, 0, 0);
        game_construct_array(0x1ea2140, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea2540, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea2a20, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1ea1dc0))->initialize, int(0x1ea1d20));
        CObject_construct2(0x1ea2ed0, 1.0f);
        charaHand().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1ea2fac, 0, 0);
        game_construct_array(0x1ea32f0, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea36f0, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea3bd0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1ea2f70))->initialize, int(0x1ea2ed0));
        CObject_construct2(0x1ea4080, 1.0f);
        mainWeapon().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1ea415c, 0, 0);
        game_construct_array(0x1ea44a0, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea48a0, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea4d80, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1ea4120))->initialize, int(0x1ea4080));
        CObject_construct2(0x1ea5230, 1.0f);
        dunDefaultWeapon().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1ea530c, 0, 0);
        game_construct_array(0x1ea5650, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea5a50, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea5f30, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1ea52d0))->initialize, int(0x1ea5230));
        CObject_construct2(0x1ea63e0, 1.0f);
        crashWeapon().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1ea64bc, 0, 0);
        game_construct_array(0x1ea6800, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea6c00, 0x143610, 0, 128, 8);
        game_construct_array(0x1ea70e0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1ea6480))->initialize, int(0x1ea63e0));
        game_construct_array(0x1ea8460, 0x156a70, 0, 5280, 6);
        CObject_construct2(0x1eb0020, 1.0f);
        waterSplash().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1eb00fc, 0, 0);
        game_construct_array(0x1eb0440, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb0840, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb0d20, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1eb00c0))->initialize, int(0x1eb0020));
        CObject_construct2(0x1eb11d0, 1.0f);
        trapCircle().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1eb12ac, 0, 0);
        game_construct_array(0x1eb15f0, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb19f0, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb1ed0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1eb1270))->initialize, int(0x1eb11d0));
        game_construct_array(0x1eb2380, 0x1670a0, 0, 88, 16);
        CObject_construct2(0x1eb2900, 1.0f);
        escapeEffect().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1eb29dc, 0, 0);
        game_construct_array(0x1eb2d20, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb3120, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb3600, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1eb29a0))->initialize, int(0x1eb2900));
        CObject_construct2(0x1eb3ad0, 1.0f);
        newChangeFx().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1eb3bac, 0, 0);
        game_construct_array(0x1eb3ef0, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb42f0, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb47d0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1eb3b70))->initialize, int(0x1eb3ad0));
        CObject_construct2(0x1eb4ca0, 1.0f);
        shortAtraEffect().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1eb4d7c, 0, 0);
        game_construct_array(0x1eb50c0, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb54c0, 0x143610, 0, 128, 8);
        game_construct_array(0x1eb59a0, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, 0x1eb4d40))->initialize, int(0x1eb4ca0));
        CRunEffect_construct(0x1eb6310);
        CWind_construct(0x1eb63e0);
        ClsMes_construct(0x1eb6420);
        ClsMes_construct(0x1eb7be0);
        ClsMes_construct(0x1eb93a0);
        ClsMes_construct(0x1ebab60);
        ClsMes_construct(0x1ebc320);
        CObject_construct2(0x1ebdae0, 1.0f);
        weaponCrashEffect().vtable = 0x2a1720;
        game_construct_array(0x1ebe140, 0x1436e0, 0, 1632, 16);
        game_construct_array(0x1ec5130, 0x12a1c0, 0, 608, 16);
        game_construct_array(0x1ec8940, 0x143680, 0, 41312, 5);
        CTextureAnime_construct2(0x1f00150, 0, 0);
        game_construct_array(0x1f00340, 0x1670a0, 0, 88, 96);
        game_construct_array(0x1f02440, 0x1670a0, 0, 88, 128);
        game_construct_array(0x1f05040, 0x1670a0, 0, 88, 64);
        CDataAlloc2_1_construct2(0x1f06640, -1);
        CDataAlloc2_1_construct2(0x1f06650, -1);
        CDataAlloc2_1_construct2(0x1f06660, -1);
        CDataAlloc2_1_construct2(0x1f06670, -1);
        CDataAlloc2_1_construct2(0x1f06680, -1);
        CDataAlloc2_1_construct2(0x1f06690, -1);
        CDataAlloc2_1_construct2(0x1f066a0, -1);
        CDataAlloc2_1_construct2(0x1f066b0, -1);
        CDataAlloc2_1_construct2(0x1f066c0, -1);
        CDataAlloc2_1_construct2(0x1f066d0, -1);
        game_construct_array(0x1f066e0, 0x143820, 0, 16, 16);
        game_construct_array(0x1f067e0, 0x143820, 0, 16, 6);
        CDataAlloc2_1_construct2(0x1f06840, -1);
        CDataAlloc2_1_construct2(0x1f06850, -1);
        CDataAlloc2_1_construct2(0x1f06860, -1);
        return CDataAlloc2_1_construct2(0x1f06870, -1);
    }
}
