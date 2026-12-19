// The static initializers of the game's source files (__sinit_<file>.cpp): each constructs its file's global objects
// (the managers, tables and effects declared at file scope) before main, called from the C++ runtime's start-up.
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
    DC_ROUTINE(0x29fe80, "__sinit_dataset.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x29fe9c: goto L29fe9c;
        case 0x29feb0: goto L29feb0;
        case 0x29fec4: goto L29fec4;
        case 0x29fed8: goto L29fed8;
        case 0x29feec: goto L29feec;
        case 0x29ff00: goto L29ff00;
        case 0x29ff14: goto L29ff14;
        case 0x29ff30: goto L29ff30;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab010;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29fe9c)) // CDataAlloc2_1_::__ct
            return;
    L29fe9c:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab020;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29feb0)) // CDataAlloc2_1_::__ct
            return;
    L29feb0:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab030;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29fec4)) // CDataAlloc2_1_::__ct
            return;
    L29fec4:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab040;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29fed8)) // CDataAlloc2_1_::__ct
            return;
    L29fed8:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab050;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29feec)) // CDataAlloc2_1_::__ct
            return;
    L29feec:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab060;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29ff00)) // CDataAlloc2_1_::__ct
            return;
    L29ff00:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab070;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29ff14)) // CDataAlloc2_1_::__ct
            return;
    L29ff14:
        r[1].ud[0] = 0x1c70000;
        dataAllocCount(call.ram).count = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c74990;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x29ff30)) // CDataAlloc2_1_::__ct
            return;
    L29ff30:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x29fe80, 0x29fe9c, 0x29feb0, 0x29fec4, 0x29fed8, 0x29feec, 0x29ff00, 0x29ff14, 0x29ff30);

    // __sinit_mglib.cpp(): it calls __construct_array, CTextureManager::Initialize.
    DC_ROUTINE(0x29ff40, "__sinit_mglib.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0004: goto L2a0004;
        case 0x2a0028: goto L2a0028;
        case 0x2a003c: goto L2a003c;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).height = 0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).width = 0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).y = 0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).x = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).word314 = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).word310 = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).scissorForce = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).word31C = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).drawMode = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).word324 = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogScale = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogOffset = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogMin = 0;
        r[2].ud[0] = 0x437f0000;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogMax = r[2].uw[0];
        r[2].ud[0] = 0xff;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogB = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogG = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogR = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).skyFlag = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75888;
        r[2].ud[0] = 0x130000;
        r[5].ud[0] = 0x130f60;
        r[6] = {};
        r[7].ud[0] = 0x3c;
        r[8].ud[0] = 0x48;
        if (call.callGuest(8, 0x1222d0, 0x2a0004)) // __construct_array
            return;
    L2a0004:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c76968;
        r[2].ud[0] = 0x130000;
        r[5].ud[0] = 0x130ef0;
        r[6] = {};
        r[7].ud[0] = 0x50;
        r[8].ud[0] = 0xc4;
        if (call.callGuest(8, 0x1222d0, 0x2a0028)) // __construct_array
            return;
    L2a0028:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x2a003c)) // CTextureManager::Initialize
            return;
    L2a003c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x29ff40, 0x2a0004, 0x2a0028, 0x2a003c);

    // __sinit_main.cpp(): it calls CRunScript::CRunScript, CDataAlloc_1_6000_::CDataAlloc_1_6000_,
    // CSaveData::CSaveData, CDataAlloc2_1_::CDataAlloc2_1_.
    DC_ROUTINE(0x2a0050, "__sinit_main.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0068: goto L2a0068;
        case 0x2a0078: goto L2a0078;
        case 0x2a0088: goto L2a0088;
        case 0x2a0098: goto L2a0098;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc9b0;
        if (call.callGuest(8, 0x23d940, 0x2a0068)) // CRunScript::__ct
            return;
    L2a0068:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbca00;
        if (call.callGuest(8, 0x143850, 0x2a0078)) // CDataAlloc_1_6000_::__ct
            return;
    L2a0078:
        r[2].ud[0] = 0x1cd0000;
        r[4].ud[0] = 0x1cd4140;
        if (call.callGuest(8, 0x158d30, 0x2a0088)) // CSaveData::CSaveData
            return;
    L2a0088:
        r[2].ud[0] = 0x1ce0000;
        r[4].ud[0] = 0x1ce7560;
        if (call.callGuest(8, 0x143820, 0x2a0098)) // CDataAlloc2_1_::__ct
            return;
    L2a0098:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0050, 0x2a0068, 0x2a0078, 0x2a0088, 0x2a0098);

    // __sinit_nowload.cpp(): it calls CTexture::CTexture.
    DC_ROUTINE(0x2a00b0, "__sinit_nowload.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a00c8: goto L2a00c8;
        case 0x2a00d8: goto L2a00d8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb390;
        if (call.callGuest(8, 0x130ef0, 0x2a00c8)) // CTexture::CTexture
            return;
    L2a00c8:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb3e0;
        if (call.callGuest(8, 0x130ef0, 0x2a00d8)) // CTexture::CTexture
            return;
    L2a00d8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a00b0, 0x2a00c8, 0x2a00d8);

    // __sinit_object.cpp(): it calls CFrameAttr::CFrameAttr.
    DC_ROUTINE(0x2a00f0, "__sinit_object.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0108: goto L2a0108;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb430;
        if (call.callGuest(8, 0x127d40, 0x2a0108)) // C::__ct
            return;
    L2a0108:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a00f0, 0x2a0108);

    // __sinit_sysmes.cpp(): it calls ClsMes::ClsMes.
    DC_ROUTINE(0x2a0120, "__sinit_sysmes.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0138: goto L2a0138;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb630;
        if (call.callGuest(8, 0x14d7c0, 0x2a0138)) // ClsMes::ClsMes
            return;
    L2a0138:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0120, 0x2a0138);

    // __sinit_objanime.cpp(): it calls CFireOmni::CFireOmni, CCandleEffect::CCandleEffect.
    DC_ROUTINE(0x2a0150, "__sinit_objanime.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0168: goto L2a0168;
        case 0x2a0178: goto L2a0178;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18ef0;
        if (call.callGuest(8, 0x161650, 0x2a0168)) // C::__ct
            return;
    L2a0168:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18f30;
        if (call.callGuest(8, 0x163a60, 0x2a0178)) // CCandleEffect::__ct
            return;
    L2a0178:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0150, 0x2a0168, 0x2a0178);

    // __sinit_ebattle.cpp(): a leaf (no calls).
    DC_ROUTINE(0x2a0190, "__sinit_ebattle.cpp", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1d20000;
        ebDrawRect(call.ram).h = 0;
        r[1].ud[0] = 0x1d20000;
        ebDrawRect(call.ram).w = 0;
        r[1].ud[0] = 0x1d20000;
        ebDrawRect(call.ram).y = 0;
        r[1].ud[0] = 0x1d20000;
        ebDrawRect(call.ram).x = 0;
        r[3].ud[0] = 0x100;
        r[1].ud[0] = 0x2a0000;
        caution(call.ram).texU = r[3].uw[0];
        r[1].ud[0] = 0x2a0000;
        caution(call.ram).texV = 0;
        r[3].ud[0] = 0x38;
        r[1].ud[0] = 0x2a0000;
        caution(call.ram).width = r[3].uw[0];
        r[1].ud[0] = 0x2a0000;
        caution(call.ram).height = r[3].uw[0];
        return;
    }

    // __sinit_editetc.cpp(): it calls CTexture::CTexture.
    DC_ROUTINE(0x2a01e0, "__sinit_editetc.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a01f8: goto L2a01f8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19aa0;
        if (call.callGuest(8, 0x130ef0, 0x2a01f8)) // CTexture::CTexture
            return;
    L2a01f8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a01e0, 0x2a01f8);

    // __sinit_editloop.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CEffectGroup::Initialize, CWind::CWind,
    // ClsMes::ClsMes, __construct_array, CObject::CObject, CTextureAnime::CTextureAnime, CRunEffect::CRunEffect and
    // others.
    DC_ROUTINE(0x2a0210, "__sinit_editloop.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a022c: goto L2a022c;
        case 0x2a0240: goto L2a0240;
        case 0x2a0254: goto L2a0254;
        case 0x2a0268: goto L2a0268;
        case 0x2a027c: goto L2a027c;
        case 0x2a0290: goto L2a0290;
        case 0x2a02a4: goto L2a02a4;
        case 0x2a02b8: goto L2a02b8;
        case 0x2a02cc: goto L2a02cc;
        case 0x2a02e0: goto L2a02e0;
        case 0x2a02f4: goto L2a02f4;
        case 0x2a0304: goto L2a0304;
        case 0x2a0314: goto L2a0314;
        case 0x2a0324: goto L2a0324;
        case 0x2a0334: goto L2a0334;
        case 0x2a0344: goto L2a0344;
        case 0x2a0354: goto L2a0354;
        case 0x2a0364: goto L2a0364;
        case 0x2a0374: goto L2a0374;
        case 0x2a0398: goto L2a0398;
        case 0x2a03ac: goto L2a03ac;
        case 0x2a03c4: goto L2a03c4;
        case 0x2a03ec: goto L2a03ec;
        case 0x2a0410: goto L2a0410;
        case 0x2a0434: goto L2a0434;
        case 0x2a0458: goto L2a0458;
        case 0x2a0470: goto L2a0470;
        case 0x2a0498: goto L2a0498;
        case 0x2a04a8: goto L2a04a8;
        case 0x2a04d4: goto L2a04d4;
        case 0x2a04f0: goto L2a04f0;
        case 0x2a051c: goto L2a051c;
        case 0x2a0538: goto L2a0538;
        case 0x2a0564: goto L2a0564;
        case 0x2a0580: goto L2a0580;
        case 0x2a05ac: goto L2a05ac;
        case 0x2a05c8: goto L2a05c8;
        case 0x2a05f4: goto L2a05f4;
        case 0x2a0610: goto L2a0610;
        case 0x2a063c: goto L2a063c;
        case 0x2a0658: goto L2a0658;
        case 0x2a067c: goto L2a067c;
        case 0x2a068c: goto L2a068c;
        case 0x2a06a4: goto L2a06a4;
        case 0x2a06c8: goto L2a06c8;
        case 0x2a06ec: goto L2a06ec;
        case 0x2a0700: goto L2a0700;
        case 0x2a0714: goto L2a0714;
        case 0x2a0728: goto L2a0728;
        case 0x2a073c: goto L2a073c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b340;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a022c)) // CDataAlloc2_1_::__ct
            return;
    L2a022c:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b350;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0240)) // CDataAlloc2_1_::__ct
            return;
    L2a0240:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b360;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0254)) // CDataAlloc2_1_::__ct
            return;
    L2a0254:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b370;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0268)) // CDataAlloc2_1_::__ct
            return;
    L2a0268:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b380;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a027c)) // CDataAlloc2_1_::__ct
            return;
    L2a027c:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0290)) // CDataAlloc2_1_::__ct
            return;
    L2a0290:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3a0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a02a4)) // CDataAlloc2_1_::__ct
            return;
    L2a02a4:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3b0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a02b8)) // CDataAlloc2_1_::__ct
            return;
    L2a02b8:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3c0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a02cc)) // CDataAlloc2_1_::__ct
            return;
    L2a02cc:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3d0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a02e0)) // CDataAlloc2_1_::__ct
            return;
    L2a02e0:
        r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x164b20, 0x2a02f4)) // CEffectGroup::Initialize
            return;
    L2a02f4:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b520;
        if (call.callGuest(8, 0x13b5e0, 0x2a0304)) // CWind::__ct
            return;
    L2a0304:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b550;
        if (call.callGuest(8, 0x14d7c0, 0x2a0314)) // ClsMes::ClsMes
            return;
    L2a0314:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1cd10;
        if (call.callGuest(8, 0x14d7c0, 0x2a0324)) // ClsMes::ClsMes
            return;
    L2a0324:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1e4d0;
        if (call.callGuest(8, 0x14d7c0, 0x2a0334)) // ClsMes::ClsMes
            return;
    L2a0334:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1fc90;
        if (call.callGuest(8, 0x14d7c0, 0x2a0344)) // ClsMes::ClsMes
            return;
    L2a0344:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d21450;
        if (call.callGuest(8, 0x14d7c0, 0x2a0354)) // ClsMes::ClsMes
            return;
    L2a0354:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d22c10;
        if (call.callGuest(8, 0x14d7c0, 0x2a0364)) // ClsMes::ClsMes
            return;
    L2a0364:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d243d0;
        if (call.callGuest(8, 0x14d7c0, 0x2a0374)) // ClsMes::ClsMes
            return;
    L2a0374:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d25b90;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156a70;
        r[6] = {};
        r[7].ud[0] = 0x14a0;
        r[8].ud[0] = 0xa;
        if (call.callGuest(8, 0x1222d0, 0x2a0398)) // __construct_array
            return;
    L2a0398:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331b0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a03ac)) // CDataAlloc2_1_::__ct
            return;
    L2a03ac:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        if (call.callGuest(8, 0x157010, 0x2a03c4)) // CObject::CObject
            return;
    L2a03c4:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        r[1].ud[0] = 0x1d30000;
        townMainChara(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d3329c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a03ec)) // CTextureAnime::__ct
            return;
    L2a03ec:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d335e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0410)) // __construct_array
            return;
    L2a0410:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d339e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0434)) // __construct_array
            return;
    L2a0434:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d33ec0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x2a0458)) // __construct_array
            return;
    L2a0458:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        r[25].ud[0] = sx(townMainChara(call.ram).vtable);
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2a0470))
            return;
    L2a0470:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a11e0;
        r[1].ud[0] = 0x1d30000;
        townMainChara(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        r[25].ud[0] = sx(townMainChara(call.ram).vtable);
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2a0498))
            return;
    L2a0498:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34460;
        if (call.callGuest(8, 0x1639f0, 0x2a04a8)) // CRunEffect::__ct
            return;
    L2a04a8:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        if (call.callGuest(8, 0x124bf0, 0x2a04d4)) // CCamera::__ct
            return;
    L2a04d4:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d30000;
        r[6].ud[0] = 0x1d34530;
        if (call.callGuest(8, 0x122930, 0x2a04f0)) // __register_global_object
            return;
    L2a04f0:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34840;
        if (call.callGuest(8, 0x124bf0, 0x2a051c)) // CCamera::__ct
            return;
    L2a051c:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d30000;
        r[6].ud[0] = 0x1d34830;
        if (call.callGuest(8, 0x122930, 0x2a0538)) // __register_global_object
            return;
    L2a0538:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34b40;
        if (call.callGuest(8, 0x124bf0, 0x2a0564)) // CCamera::__ct
            return;
    L2a0564:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d30000;
        r[6].ud[0] = 0x1d34b30;
        if (call.callGuest(8, 0x122930, 0x2a0580)) // __register_global_object
            return;
    L2a0580:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34e40;
        if (call.callGuest(8, 0x124bf0, 0x2a05ac)) // CCamera::__ct
            return;
    L2a05ac:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d30000;
        r[6].ud[0] = 0x1d34e30;
        if (call.callGuest(8, 0x122930, 0x2a05c8)) // __register_global_object
            return;
    L2a05c8:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35140;
        if (call.callGuest(8, 0x124bf0, 0x2a05f4)) // CCamera::__ct
            return;
    L2a05f4:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d30000;
        r[6].ud[0] = 0x1d35130;
        if (call.callGuest(8, 0x122930, 0x2a0610)) // __register_global_object
            return;
    L2a0610:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35440;
        if (call.callGuest(8, 0x124bf0, 0x2a063c)) // CCamera::__ct
            return;
    L2a063c:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d30000;
        r[6].ud[0] = 0x1d35430;
        if (call.callGuest(8, 0x122930, 0x2a0658)) // __register_global_object
            return;
    L2a0658:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35750;
        r[2].ud[0] = 0x180000;
        r[5].ud[0] = 0x183760;
        r[6] = {};
        r[7].ud[0] = 0x40;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a067c)) // __construct_array
            return;
    L2a067c:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d359d0;
        if (call.callGuest(8, 0x12a260, 0x2a068c)) // C::__ct
            return;
    L2a068c:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35c60;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a06a4)) // CTextureAnime::__ct
            return;
    L2a06a4:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d35e50;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x1222d0, 0x2a06c8)) // __construct_array
            return;
    L2a06c8:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d37450;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x1222d0, 0x2a06ec)) // __construct_array
            return;
    L2a06ec:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a050;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0700)) // CDataAlloc2_1_::__ct
            return;
    L2a0700:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a060;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0714)) // CDataAlloc2_1_::__ct
            return;
    L2a0714:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a070;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0728)) // CDataAlloc2_1_::__ct
            return;
    L2a0728:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a073c)) // CDataAlloc2_1_::__ct
            return;
    L2a073c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0210, 0x2a022c, 0x2a0240, 0x2a0254, 0x2a0268, 0x2a027c, 0x2a0290, 0x2a02a4, 0x2a02b8, 0x2a02cc,
               0x2a02e0, 0x2a02f4, 0x2a0304, 0x2a0314, 0x2a0324, 0x2a0334, 0x2a0344, 0x2a0354, 0x2a0364, 0x2a0374,
               0x2a0398, 0x2a03ac, 0x2a03c4, 0x2a03ec, 0x2a0410, 0x2a0434, 0x2a0458, 0x2a0470, 0x2a0498, 0x2a04a8,
               0x2a04d4, 0x2a04f0, 0x2a051c, 0x2a0538, 0x2a0564, 0x2a0580, 0x2a05ac, 0x2a05c8, 0x2a05f4, 0x2a0610,
               0x2a063c, 0x2a0658, 0x2a067c, 0x2a068c, 0x2a06a4, 0x2a06c8, 0x2a06ec, 0x2a0700, 0x2a0714, 0x2a0728,
               0x2a073c);

    // __sinit_editloop3.cpp(): it calls __construct_array, CObject::CObject, CTextureAnime::CTextureAnime,
    // CCamera::CCamera, __register_global_object, CRunScript::CRunScript.
    DC_ROUTINE(0x2a0750, "__sinit_editloop3.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a077c: goto L2a077c;
        case 0x2a07a0: goto L2a07a0;
        case 0x2a07c4: goto L2a07c4;
        case 0x2a07e8: goto L2a07e8;
        case 0x2a0820: goto L2a0820;
        case 0x2a0848: goto L2a0848;
        case 0x2a086c: goto L2a086c;
        case 0x2a0890: goto L2a0890;
        case 0x2a08b4: goto L2a08b4;
        case 0x2a08cc: goto L2a08cc;
        case 0x2a08e4: goto L2a08e4;
        case 0x2a0900: goto L2a0900;
        case 0x2a0910: goto L2a0910;
        case 0x2a0920: goto L2a0920;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3dd20;
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x199f50;
        r[6] = {};
        r[7].ud[0] = 0x88;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x2a077c)) // __construct_array
            return;
    L2a077c:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3e5a0;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x2a07a0)) // __construct_array
            return;
    L2a07a0:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d41150;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x154b80;
        r[6] = {};
        r[7].ud[0] = 0xd0;
        r[8].ud[0] = 0xa;
        if (call.callGuest(8, 0x1222d0, 0x2a07c4)) // __construct_array
            return;
    L2a07c4:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d41970;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x140;
        if (call.callGuest(8, 0x1222d0, 0x2a07e8)) // __construct_array
            return;
    L2a07e8:
        r[1].ud[0] = 0x1d50000;
        spriteTable(call.ram).entries = 0;
        r[1].ud[0] = 0x1d50000;
        spriteTable(call.ram).count = 0;
        r[1].ud[0] = 0x1d50000;
        spriteTableBack(call.ram).entries = 0;
        r[1].ud[0] = 0x1d50000;
        spriteTableBack(call.ram).count = 0;
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48fb0;
        if (call.callGuest(8, 0x157010, 0x2a0820)) // CObject::CObject
            return;
    L2a0820:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        r[1].ud[0] = 0x1d50000;
        sceneData(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4908c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a0848)) // CTextureAnime::__ct
            return;
    L2a0848:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d493d0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a086c)) // __construct_array
            return;
    L2a086c:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d497d0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0890)) // __construct_array
            return;
    L2a0890:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d49cb0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x2a08b4)) // __construct_array
            return;
    L2a08b4:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48fb0;
        r[25].ud[0] = sx(sceneData(call.ram).vtable);
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2a08cc))
            return;
    L2a08cc:
        r[2].ud[0] = 0x40800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a170;
        if (call.callGuest(8, 0x1246f0, 0x2a08e4)) // CCamera::__ct
            return;
    L2a08e4:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124770;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d4a160;
        if (call.callGuest(8, 0x122930, 0x2a0900)) // __register_global_object
            return;
    L2a0900:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a430;
        if (call.callGuest(8, 0x23d940, 0x2a0910)) // CRunScript::__ct
            return;
    L2a0910:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4a480;
        if (call.callGuest(8, 0x23d940, 0x2a0920)) // CRunScript::__ct
            return;
    L2a0920:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0750, 0x2a077c, 0x2a07a0, 0x2a07c4, 0x2a07e8, 0x2a0820, 0x2a0848, 0x2a086c, 0x2a0890, 0x2a08b4,
               0x2a08cc, 0x2a08e4, 0x2a0900, 0x2a0910, 0x2a0920);

    // __sinit_edit_in.cpp(): it calls CTextureAnime::CTextureAnime, __construct_array, CFireOmni::CFireOmni,
    // CWater::CWater, CCameraFollow::CCameraFollow, __register_global_object, CCamera::CCamera.
    DC_ROUTINE(0x2a0930, "__sinit_edit_in.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0950: goto L2a0950;
        case 0x2a0974: goto L2a0974;
        case 0x2a0984: goto L2a0984;
        case 0x2a09a8: goto L2a09a8;
        case 0x2a09cc: goto L2a09cc;
        case 0x2a09dc: goto L2a09dc;
        case 0x2a0a08: goto L2a0a08;
        case 0x2a0a24: goto L2a0a24;
        case 0x2a0a50: goto L2a0a50;
        case 0x2a0a6c: goto L2a0a6c;
        case 0x2a0a98: goto L2a0a98;
        case 0x2a0ab4: goto L2a0ab4;
        case 0x2a0acc: goto L2a0acc;
        case 0x2a0ae8: goto L2a0ae8;
        case 0x2a0b00: goto L2a0b00;
        case 0x2a0b1c: goto L2a0b1c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4bda0;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a0950)) // CTextureAnime::__ct
            return;
    L2a0950:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4bf90;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x1222d0, 0x2a0974)) // __construct_array
            return;
    L2a0974:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4d590;
        if (call.callGuest(8, 0x161650, 0x2a0984)) // C::__ct
            return;
    L2a0984:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4d5f0;
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x19a960;
        r[6] = {};
        r[7].ud[0] = 0x2a0;
        r[8].ud[0] = 0xa;
        if (call.callGuest(8, 0x1222d0, 0x2a09a8)) // __construct_array
            return;
    L2a09a8:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d4f030;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 4;
        if (call.callGuest(8, 0x1222d0, 0x2a09cc)) // __construct_array
            return;
    L2a09cc:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d53780;
        if (call.callGuest(8, 0x1615c0, 0x2a09dc)) // CWater::__ct
            return;
    L2a09dc:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d53ab0;
        if (call.callGuest(8, 0x124bf0, 0x2a0a08)) // CCamera::__ct
            return;
    L2a0a08:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d53aa0;
        if (call.callGuest(8, 0x122930, 0x2a0a24)) // __register_global_object
            return;
    L2a0a24:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d53db0;
        if (call.callGuest(8, 0x124bf0, 0x2a0a50)) // CCamera::__ct
            return;
    L2a0a50:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d53da0;
        if (call.callGuest(8, 0x122930, 0x2a0a6c)) // __register_global_object
            return;
    L2a0a6c:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d540b0;
        if (call.callGuest(8, 0x124bf0, 0x2a0a98)) // CCamera::__ct
            return;
    L2a0a98:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d540a0;
        if (call.callGuest(8, 0x122930, 0x2a0ab4)) // __register_global_object
            return;
    L2a0ab4:
        r[2].ud[0] = 0x40800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d543b0;
        if (call.callGuest(8, 0x1246f0, 0x2a0acc)) // CCamera::__ct
            return;
    L2a0acc:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124770;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d543a0;
        if (call.callGuest(8, 0x122930, 0x2a0ae8)) // __register_global_object
            return;
    L2a0ae8:
        r[2].ud[0] = 0x40800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54680;
        if (call.callGuest(8, 0x1246f0, 0x2a0b00)) // CCamera::__ct
            return;
    L2a0b00:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124770;
        r[2].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d54670;
        if (call.callGuest(8, 0x122930, 0x2a0b1c)) // __register_global_object
            return;
    L2a0b1c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0930, 0x2a0950, 0x2a0974, 0x2a0984, 0x2a09a8, 0x2a09cc, 0x2a09dc, 0x2a0a08, 0x2a0a24, 0x2a0a50,
               0x2a0a6c, 0x2a0a98, 0x2a0ab4, 0x2a0acc, 0x2a0ae8, 0x2a0b00, 0x2a0b1c);

    // __sinit_fishing.cpp(): it calls CFrameVu1::CFrameVu1, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_ROUTINE(0x2a0b30, "__sinit_fishing.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0b48: goto L2a0b48;
        case 0x2a0b60: goto L2a0b60;
        case 0x2a0b88: goto L2a0b88;
        case 0x2a0bac: goto L2a0bac;
        case 0x2a0bd0: goto L2a0bd0;
        case 0x2a0bf4: goto L2a0bf4;
        case 0x2a0c0c: goto L2a0c0c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54a10;
        if (call.callGuest(8, 0x12a260, 0x2a0b48)) // C::__ct
            return;
    L2a0b48:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54c80;
        if (call.callGuest(8, 0x157010, 0x2a0b60)) // CObject::CObject
            return;
    L2a0b60:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        r[1].ud[0] = 0x1d50000;
        townRod(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54d5c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a0b88)) // CTextureAnime::__ct
            return;
    L2a0b88:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d550a0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0bac)) // __construct_array
            return;
    L2a0bac:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d554a0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0bd0)) // __construct_array
            return;
    L2a0bd0:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d55980;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x2a0bf4)) // __construct_array
            return;
    L2a0bf4:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d54c80;
        r[25].ud[0] = sx(townRod(call.ram).vtable);
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2a0c0c))
            return;
    L2a0c0c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0b30, 0x2a0b48, 0x2a0b60, 0x2a0b88, 0x2a0bac, 0x2a0bd0, 0x2a0bf4, 0x2a0c0c);

    // __sinit_dbgimp.cpp(): it calls __construct_array.
    DC_ROUTINE(0x2a0c20, "__sinit_dbgimp.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0c4c: goto L2a0c4c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d80000;
        r[4].ud[0] = 0x1d81f20;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0x30;
        if (call.callGuest(8, 0x1222d0, 0x2a0c4c)) // __construct_array
            return;
    L2a0c4c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0c20, 0x2a0c4c);

    // __sinit_monstor.cpp(): it calls __construct_array.
    DC_ROUTINE(0x2a0c60, "__sinit_monstor.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0c8c: goto L2a0c8c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d88c80;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x140;
        if (call.callGuest(8, 0x1222d0, 0x2a0c8c)) // __construct_array
            return;
    L2a0c8c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0c60, 0x2a0c8c);

    // __sinit_chargeshop.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_ROUTINE(0x2a0ca0, "__sinit_chargeshop.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0cbc: goto L2a0cbc;
        case 0x2a0cd0: goto L2a0cd0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d900b0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0cbc)) // CDataAlloc2_1_::__ct
            return;
    L2a0cbc:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d900c0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0cd0)) // CDataAlloc2_1_::__ct
            return;
    L2a0cd0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0ca0, 0x2a0cbc, 0x2a0cd0);

    // __sinit_dngmenu.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_, CObject::CObject, CTextureAnime::CTextureAnime,
    // __construct_array.
    DC_ROUTINE(0x2a0ce0, "__sinit_dngmenu.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0cfc: goto L2a0cfc;
        case 0x2a0d14: goto L2a0d14;
        case 0x2a0d3c: goto L2a0d3c;
        case 0x2a0d60: goto L2a0d60;
        case 0x2a0d84: goto L2a0d84;
        case 0x2a0da8: goto L2a0da8;
        case 0x2a0dc0: goto L2a0dc0;
        case 0x2a0de4: goto L2a0de4;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90410;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0cfc)) // CDataAlloc2_1_::__ct
            return;
    L2a0cfc:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        if (call.callGuest(8, 0x157010, 0x2a0d14)) // CObject::CObject
            return;
    L2a0d14:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        r[1].ud[0] = 0x1d90000;
        menuCharaFrame(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d9055c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x2a0d3c)) // CTextureAnime::__ct
            return;
    L2a0d3c:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d908a0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0d60)) // __construct_array
            return;
    L2a0d60:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90ca0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x2a0d84)) // __construct_array
            return;
    L2a0d84:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d91180;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x2a0da8)) // __construct_array
            return;
    L2a0da8:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        r[25].ud[0] = sx(menuCharaFrame(call.ram).vtable);
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x2a0dc0))
            return;
    L2a0dc0:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d91630;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1222d0, 0x2a0de4)) // __construct_array
            return;
    L2a0de4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0ce0, 0x2a0cfc, 0x2a0d14, 0x2a0d3c, 0x2a0d60, 0x2a0d84, 0x2a0da8, 0x2a0dc0, 0x2a0de4);

    // __sinit_menuetc.cpp(): it calls CCamera::CCamera, __register_global_object, ClsMes::ClsMes.
    DC_ROUTINE(0x2a0e00, "__sinit_menuetc.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0e20: goto L2a0e20;
        case 0x2a0e3c: goto L2a0e3c;
        case 0x2a0e4c: goto L2a0e4c;
        case 0x2a0e5c: goto L2a0e5c;
        case 0x2a0e6c: goto L2a0e6c;
        case 0x2a0e7c: goto L2a0e7c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x40800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x1246f0, 0x2a0e20)) // CCamera::__ct
            return;
    L2a0e20:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124770;
        r[2].ud[0] = 0x1da0000;
        r[6].ud[0] = 0x1da08c0;
        if (call.callGuest(8, 0x122930, 0x2a0e3c)) // __register_global_object
            return;
    L2a0e3c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x14d7c0, 0x2a0e4c)) // ClsMes::ClsMes
            return;
    L2a0e4c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        if (call.callGuest(8, 0x14d7c0, 0x2a0e5c)) // ClsMes::ClsMes
            return;
    L2a0e5c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        if (call.callGuest(8, 0x14d7c0, 0x2a0e6c)) // ClsMes::ClsMes
            return;
    L2a0e6c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14d7c0, 0x2a0e7c)) // ClsMes::ClsMes
            return;
    L2a0e7c:
        r[1].ud[0] = 0x1da0000;
        menuDispRc(call.ram).x = 0;
        r[1].ud[0] = 0x1da0000;
        menuDispRc(call.ram).y = 0;
        r[3].ud[0] = 0x280;
        r[1].ud[0] = 0x1da0000;
        menuDispRc(call.ram).w = r[3].uw[0];
        r[3].ud[0] = 0x1c0;
        r[1].ud[0] = 0x1da0000;
        menuDispRc(call.ram).h = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0e00, 0x2a0e20, 0x2a0e3c, 0x2a0e4c, 0x2a0e5c, 0x2a0e6c, 0x2a0e7c);

    // __sinit_menuetc2.cpp(): it calls CDataAlloc2_1_::CDataAlloc2_1_.
    DC_ROUTINE(0x2a0ec0, "__sinit_menuetc2.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0edc: goto L2a0edc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8d90;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x2a0edc)) // CDataAlloc2_1_::__ct
            return;
    L2a0edc:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0ec0, 0x2a0edc);

    // __sinit_menuetc4.cpp(): it calls ClsMes::ClsMes.
    DC_ROUTINE(0x2a0ef0, "__sinit_menuetc4.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2a0f08: goto L2a0f08;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da9080;
        if (call.callGuest(8, 0x14d7c0, 0x2a0f08)) // ClsMes::ClsMes
            return;
    L2a0f08:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0ef0, 0x2a0f08);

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
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1daaa00;
        if (call.callGuest(8, 0x157010, 0x2a0f54)) // CObject::CObject
            return;
    L2a0f54:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        r[1].ud[0] = 0x1db0000;
        menuWepLevelUp(call.ram).objectTable = r[2].uw[0];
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
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2a0f20, 0x2a0f3c, 0x2a0f54, 0x2a0f7c, 0x2a0fa0, 0x2a0fc4, 0x2a0fe8, 0x2a1000);
}
