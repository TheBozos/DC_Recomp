// The static initializers of the game's source files (__sinit_<file>.cpp): each constructs its file's global objects
// (the managers, tables and effects declared at file scope) before main, called from the C++ runtime's start-up.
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // __sinit_dataset.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x29fe80, "__sinit_dataset.cpp", int, __sinit_dataset_cpp, ())
    {
        CDataAlloc2_1_construct2(0x2ab010, -1);
        CDataAlloc2_1_construct2(0x2ab020, -1);
        CDataAlloc2_1_construct2(0x2ab030, -1);
        CDataAlloc2_1_construct2(0x2ab040, -1);
        CDataAlloc2_1_construct2(0x2ab050, -1);
        CDataAlloc2_1_construct2(0x2ab060, -1);
        CDataAlloc2_1_construct2(0x2ab070, -1);
        dataAllocCount().count = 0;
        return CDataAlloc2_1_construct2(0x1c74990, -1);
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
        mgRenderInfo().fogScale = 0;
        mgRenderInfo().fogOffset = 0;
        mgRenderInfo().fogMin = 0;
        mgRenderInfo().fogMax = Float(255.0f).bits;
        mgRenderInfo().fogB = 255;
        mgRenderInfo().fogG = 255;
        mgRenderInfo().fogR = 255;
        mgRenderInfo().skyFlag = 0;
        game_construct_array(0x1c75888, 0x130f60, 0, 60, 72);
        game_construct_array(0x1c76968, 0x130ef0, 0, 80, 196);
        return CTextureManager_Initialize(0x1c75870, 16352);
    }

    // __sinit_main.cpp(): it calls CRunScript::CRunScript, CDataAlloc_1_6000_::CDataAlloc_1_6000_,
    // CSaveData::CSaveData, CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x2a0050, "__sinit_main.cpp", int, __sinit_main_cpp, ())
    {
        CRunScript_construct(0x1cbc9b0);
        CDataAlloc_1_6000_construct(0x1cbca00);
        CSaveData_construct(0x1cd4140);
        return CDataAlloc2_1_construct(0x1ce7560);
    }

    // __sinit_nowload.cpp(): it calls CTexture::CTexture.
    DC_FUNCTION(0x2a00b0, "__sinit_nowload.cpp", int, __sinit_nowload_cpp, ())
    {
        CTexture_construct(0x1cfb390);
        return CTexture_construct(0x1cfb3e0);
    }

    // __sinit_object.cpp(): it calls CFrameAttr::CFrameAttr.
    DC_FUNCTION(0x2a00f0, "__sinit_object.cpp", int, __sinit_object_cpp, ())
    {
        return CFrameAttr_construct(0x1cfb430);
    }

    // __sinit_sysmes.cpp(): it calls ClsMes::ClsMes.
    DC_FUNCTION(0x2a0120, "__sinit_sysmes.cpp", int, __sinit_sysmes_cpp, ())
    {
        return ClsMes_construct(0x1cfb630);
    }

    // __sinit_objanime.cpp(): it calls CFireOmni::CFireOmni, CCandleEffect::CCandleEffect.
    DC_FUNCTION(0x2a0150, "__sinit_objanime.cpp", int, __sinit_objanime_cpp, ())
    {
        CFireOmni_construct(0x1d18ef0);
        return CCandleEffect_construct(0x1d18f30);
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
    DC_FUNCTION(0x2a01e0, "__sinit_editetc.cpp", int, __sinit_editetc_cpp, ())
    {
        return CTexture_construct(0x1d19aa0);
    }

    // __sinit_editloop.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CEffectGroup::Initialize, CWind::CWind,
    // ClsMes::ClsMes, __construct_array, CObject::CObject, CTextureAnime::CTextureAnime, CRunEffect::CRunEffect and
    // others.
    DC_FUNCTION(0x2a0210, "__sinit_editloop.cpp", int, __sinit_editloop_cpp, ())
    {
        CDataAlloc2_1_construct2(0x1d1b340, -1);
        CDataAlloc2_1_construct2(0x1d1b350, -1);
        CDataAlloc2_1_construct2(0x1d1b360, -1);
        CDataAlloc2_1_construct2(0x1d1b370, -1);
        CDataAlloc2_1_construct2(0x1d1b380, -1);
        CDataAlloc2_1_construct2(0x1d1b390, -1);
        CDataAlloc2_1_construct2(0x1d1b3a0, -1);
        CDataAlloc2_1_construct2(0x1d1b3b0, -1);
        CDataAlloc2_1_construct2(0x1d1b3c0, -1);
        CDataAlloc2_1_construct2(0x1d1b3d0, -1);
        CEffectGroup_Initialize(0x2a2838, 0, 0);
        CWind_construct(0x1d1b520);
        ClsMes_construct(0x1d1b550);
        ClsMes_construct(0x1d1cd10);
        ClsMes_construct(0x1d1e4d0);
        ClsMes_construct(0x1d1fc90);
        ClsMes_construct(0x1d21450);
        ClsMes_construct(0x1d22c10);
        ClsMes_construct(0x1d243d0);
        game_construct_array(0x1d25b90, 0x156a70, 0, 5280, 10);
        CDataAlloc2_1_construct2(0x1d331b0, -1);
        CObject_construct2(0x1d331c0, 1.0f);
        townMainChara().chara.vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1d3329c, 0, 0);
        game_construct_array(0x1d335e0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d339e0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d33ec0, 0x156b60, 0, 48, 2);
        callAt<void>(*Pointer<uint32_t>(townMainChara().chara.vtable + 196), int(0x1d331c0));
        townMainChara().chara.vtable = 0x2a11e0;
        callAt<void>(*Pointer<uint32_t>(townMainChara().chara.vtable + 196), int(0x1d331c0));
        CRunEffect_construct(0x1d34460);
        game_register_global_object(CCameraFollow_construct(0x1d34540, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d34530);
        game_register_global_object(CCameraFollow_construct(0x1d34840, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d34830);
        game_register_global_object(CCameraFollow_construct(0x1d34b40, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d34b30);
        game_register_global_object(CCameraFollow_construct(0x1d34e40, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d34e30);
        game_register_global_object(CCameraFollow_construct(0x1d35140, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d35130);
        game_register_global_object(CCameraFollow_construct(0x1d35440, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d35430);
        game_construct_array(0x1d35750, 0x183760, 0, 64, 8);
        CFrameVu1_construct(0x1d359d0);
        CTextureAnime_construct2(0x1d35c60, 0, 0);
        game_construct_array(0x1d35e50, 0x1670a0, 0, 88, 64);
        game_construct_array(0x1d37450, 0x1670a0, 0, 88, 128);
        CDataAlloc2_1_construct2(0x1d3a050, -1);
        CDataAlloc2_1_construct2(0x1d3a060, -1);
        CDataAlloc2_1_construct2(0x1d3a070, -1);
        return CDataAlloc2_1_construct2(0x1d3a080, -1);
    }

    // __sinit_editloop3.cpp(): it calls __construct_array, CObject::CObject, CTextureAnime::CTextureAnime,
    // CCamera::CCamera, __register_global_object, CRunScript::CRunScript.
    DC_FUNCTION(0x2a0750, "__sinit_editloop3.cpp", int, __sinit_editloop3_cpp, ())
    {
        game_construct_array(0x1d3dd20, 0x199f50, 0, 136, 16);
        game_construct_array(0x1d3e5a0, 0x165cb0, 0, 144, 16);
        game_construct_array(0x1d41150, 0x154b80, 0, 208, 10);
        game_construct_array(0x1d41970, 0x1670a0, 0, 88, 320);
        spriteTable().entries = 0;
        spriteTable().count = 0;
        spriteTableBack().entries = 0;
        spriteTableBack().count = 0;
        CObject_construct2(0x1d48fb0, 1.0f);
        sceneData().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1d4908c, 0, 0);
        game_construct_array(0x1d493d0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d497d0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d49cb0, 0x156b60, 0, 48, 2);
        callAt<void>(*Pointer<uint32_t>(sceneData().vtable + 196), int(0x1d48fb0));
        game_register_global_object(CCamera_construct(0x1d4a170, 4.0f), 0x124770, 0x1d4a160);
        CRunScript_construct(0x1d4a430);
        return CRunScript_construct(0x1d4a480);
    }

    // __sinit_edit_in.cpp(): it calls CTextureAnime::CTextureAnime, __construct_array, CFireOmni::CFireOmni,
    // CWater::CWater, CCameraFollow::CCameraFollow, __register_global_object, CCamera::CCamera.
    DC_FUNCTION(0x2a0930, "__sinit_edit_in.cpp", int, __sinit_edit_in_cpp, ())
    {
        CTextureAnime_construct2(0x1d4bda0, 0, 0);
        game_construct_array(0x1d4bf90, 0x1670a0, 0, 88, 64);
        CFireOmni_construct(0x1d4d590);
        game_construct_array(0x1d4d5f0, 0x19a960, 0, 672, 10);
        game_construct_array(0x1d4f030, 0x143530, 0, 4528, 4);
        CWater_construct(0x1d53780);
        game_register_global_object(CCameraFollow_construct(0x1d53ab0, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d53aa0);
        game_register_global_object(CCameraFollow_construct(0x1d53db0, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d53da0);
        game_register_global_object(CCameraFollow_construct(0x1d540b0, 60.0f, 20.0f, 0.0f, 4.0f), 0x124c80, 0x1d540a0);
        game_register_global_object(CCamera_construct(0x1d543b0, 4.0f), 0x124770, 0x1d543a0);
        return game_register_global_object(CCamera_construct(0x1d54680, 4.0f), 0x124770, 0x1d54670);
    }

    // __sinit_fishing.cpp(): it calls CFrameVu1::CFrameVu1, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_FUNCTION(0x2a0b30, "__sinit_fishing.cpp", int, __sinit_fishing_cpp, ())
    {
        CFrameVu1_construct(0x1d54a10);
        CObject_construct2(0x1d54c80, 1.0f);
        townRod().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1d54d5c, 0, 0);
        game_construct_array(0x1d550a0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d554a0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d55980, 0x156b60, 0, 48, 2);
        return callAt<int>(*Pointer<uint32_t>(townRod().vtable + 196), int(0x1d54c80));
    }

    // __sinit_dbgimp.cpp(): it calls __construct_array.
    DC_FUNCTION(0x2a0c20, "__sinit_dbgimp.cpp", int, __sinit_dbgimp_cpp, ())
    {
        return game_construct_array(0x1d81f20, 0x165cb0, 0, 144, 48);
    }

    // __sinit_monstor.cpp(): it calls __construct_array.
    DC_FUNCTION(0x2a0c60, "__sinit_monstor.cpp", int, __sinit_monstor_cpp, ())
    {
        return game_construct_array(0x1d88c80, 0x1670a0, 0, 88, 320);
    }

    // __sinit_chargeshop.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x2a0ca0, "__sinit_chargeshop.cpp", int, __sinit_chargeshop_cpp, ())
    {
        CDataAlloc2_1_construct2(0x1d900b0, -1);
        return CDataAlloc2_1_construct2(0x1d900c0, -1);
    }

    // __sinit_dngmenu.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_FUNCTION(0x2a0ce0, "__sinit_dngmenu.cpp", int, __sinit_dngmenu_cpp, ())
    {
        CDataAlloc2_1_construct2(0x1d90410, -1);
        CObject_construct2(0x1d90480, 1.0f);
        menuCharaFrame().vtable = 0x2a12b0;
        CTextureAnime_construct2(0x1d9055c, 0, 0);
        game_construct_array(0x1d908a0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d90ca0, 0x143610, 0, 128, 8);
        game_construct_array(0x1d91180, 0x156b60, 0, 48, 2);
        callAt<void>(*Pointer<uint32_t>(menuCharaFrame().vtable + 196), int(0x1d90480));
        return game_construct_array(0x1d91630, 0x143530, 0, 4528, 12);
    }

    // __sinit_menuetc.cpp(): it calls CCamera::CCamera, __register_global_object, ClsMes::ClsMes.
    DC_FUNCTION(0x2a0e00, "__sinit_menuetc.cpp", int, __sinit_menuetc_cpp, ())
    {
        game_register_global_object(CCamera_construct(0x1da08d0, 4.0f), 0x124770, 0x1da08c0);
        ClsMes_construct(0x1da0b90);
        ClsMes_construct(0x1da2350);
        ClsMes_construct(0x1da3b10);
        int construct = ClsMes_construct(0x1da52d0);
        menuDispRc().x = 0;
        menuDispRc().y = 0;
        menuDispRc().w = 640;
        menuDispRc().h = 448;
        return construct;
    }

    // __sinit_menuetc2.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_FUNCTION(0x2a0ec0, "__sinit_menuetc2.cpp", int, __sinit_menuetc2_cpp, ())
    {
        return CDataAlloc2_1_construct2(0x1da8d90, -1);
    }

    // __sinit_menuetc4.cpp(): it calls ClsMes::ClsMes.
    DC_FUNCTION(0x2a0ef0, "__sinit_menuetc4.cpp", int, __sinit_menuetc4_cpp, ())
    {
        return ClsMes_construct(0x1da9080);
    }

    // __sinit_m_effect.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_ROUTINE(0x2a0f20, "__sinit_m_effect.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0f3c: goto L2a0f3c;
        case 0x2a0f54: goto L2a0f54;
        case 0x2a0f7c: goto L2a0f7c;
        case 0x2a0fa0: goto L2a0fa0;
        case 0x2a0fc4: goto L2a0fc4;
        case 0x2a0fe8: goto L2a0fe8;
        case 0x2a1000: goto L2a1000;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daa8d0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0f3c)) // CDataAlloc2_1_::__ct
            return;
    L2a0f3c:
        f[12] = 0x3f800000;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daaa00;
        if (call.callGuest(8, 0x157010, 0x2a0f54)) // CObject::CObject
            return;
    L2a0f54:
        r[2].ud[0] = 0x2a0000;
        r[1].ud[0] = 0x1db0000;
        menuWepLevelUp(call.ram).objectTable = 0x2a12b0u;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daaadc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a0f7c)) // CTextureAnime::__ct
            return;
    L2a0f7c:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daae20;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0fa0)) // __construct_array
            return;
    L2a0fa0:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dab220;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0fc4)) // __construct_array
            return;
    L2a0fc4:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dab700;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x2a0fe8)) // __construct_array
            return;
    L2a0fe8:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daaa00;
        r[25].ud[0] = sx(menuWepLevelUp(call.ram).objectTable);
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2a1000))
            return;
    L2a1000:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0f20, 0x2a0f3c, 0x2a0f54, 0x2a0f7c, 0x2a0fa0, 0x2a0fc4, 0x2a0fe8, 0x2a1000);
}
