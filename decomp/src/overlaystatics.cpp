// The overlays' static initializers (__sinit_<file>.cpp): each constructs its file's global objects (the cameras, the
// message windows, the effect groups, the data allocators, the texture and model records) as the overlay is loaded. The
// title overlay has six (the opening's, its four scenes', the rush movie's), the dungeon's one (the game loop's).
// Their objects stay in guest RAM: their addresses are passed to the constructors.
#include "dc/decomp/ps2float.h"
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
    DC_OVERLAY_ROUTINE(title, 0x1de0f80, "__sinit_opening.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de0fac: goto L1de0fac;
        case 0x1de0fc0: goto L1de0fc0;
        case 0x1de0fe4: goto L1de0fe4;
        case 0x1de0ff8: goto L1de0ff8;
        case 0x1de100c: goto L1de100c;
        case 0x1de1020: goto L1de1020;
        case 0x1de1044: goto L1de1044;
        case 0x1de1070: goto L1de1070;
        case 0x1de108c: goto L1de108c;
        case 0x1de10b0: goto L1de10b0;
        case 0x1de10c0: goto L1de10c0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defe00;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143820;
        r[6] = {};
        r[7].ud[0] = 0x10;
        r[8].ud[0] = 0x7;
        if (call.callGuest(8, 0x1222d0, 0x1de0fac)) // __construct_array
            return;
    L1de0fac:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defe70;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de0fc0)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de0fc0:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defe80;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143820;
        r[6] = {};
        r[7].ud[0] = 0x10;
        r[8].ud[0] = 0x3;
        if (call.callGuest(8, 0x1222d0, 0x1de0fe4)) // __construct_array
            return;
    L1de0fe4:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defeb0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de0ff8)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de0ff8:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defec0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de100c)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de100c:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defed0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de1020)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de1020:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1defee0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x17;
        if (call.callGuest(8, 0x1222d0, 0x1de1044)) // __construct_array
            return;
    L1de1044:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        if (call.callGuest(8, 0x124bf0, 0x1de1070)) // __ct__13CCameraFollowFffff
            return;
    L1de1070:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1e10000;
        r[6].ud[0] = 0x1e095c8;
        if (call.callGuest(8, 0x122930, 0x1de108c)) // __register_global_object
            return;
    L1de108c:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e098d0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x3;
        if (call.callGuest(8, 0x1222d0, 0x1de10b0)) // __construct_array
            return;
    L1de10b0:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e0cdf0;
        if (call.callGuest(8, 0x14d7c0, 0x1de10c0)) // __ct__6ClsMesFv
            return;
    L1de10c0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de0f80, 0x1de0fac, 0x1de0fc0, 0x1de0fe4, 0x1de0ff8, 0x1de100c, 0x1de1020, 0x1de1044,
        0x1de1070, 0x1de108c, 0x1de10b0, 0x1de10c0);

    // __sinit_op_a.cpp(): it calls __construct_array, Initialize__4CMapFv, __ct__9CFireOmniFv, __ct__7CObjectFf,
    // __ct__13CTextureAnimeFP13CTexAnimeDatai, Initialize__12CEffectGroupFP7CEffecti.
    DC_OVERLAY_ROUTINE(title, 0x1de10d0, "__sinit_op_a.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de10fc: goto L1de10fc;
        case 0x1de1120: goto L1de1120;
        case 0x1de1130: goto L1de1130;
        case 0x1de1154: goto L1de1154;
        case 0x1de1178: goto L1de1178;
        case 0x1de1188: goto L1de1188;
        case 0x1de11ac: goto L1de11ac;
        case 0x1de11d0: goto L1de11d0;
        case 0x1de11e0: goto L1de11e0;
        case 0x1de1204: goto L1de1204;
        case 0x1de1214: goto L1de1214;
        case 0x1de122c: goto L1de122c;
        case 0x1de1254: goto L1de1254;
        case 0x1de1278: goto L1de1278;
        case 0x1de129c: goto L1de129c;
        case 0x1de12c0: goto L1de12c0;
        case 0x1de12d8: goto L1de12d8;
        case 0x1de12ec: goto L1de12ec;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143410;
        r[6] = {};
        r[7].ud[0] = 0x18;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1de10fc)) // __construct_array
            return;
    L1de10fc:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a5d0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x157970;
        r[6] = {};
        r[7].ud[0] = 0xf0;
        r[8].ud[0] = 0xa;
        if (call.callGuest(8, 0x1222d0, 0x1de1120)) // __construct_array
            return;
    L1de1120:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143aa0, 0x1de1130)) // Initialize__4CMapFv
            return;
    L1de1130:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143410;
        r[6] = {};
        r[7].ud[0] = 0x18;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1de1154)) // __construct_array
            return;
    L1de1154:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1b0c0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x157970;
        r[6] = {};
        r[7].ud[0] = 0xf0;
        r[8].ud[0] = 0xa;
        if (call.callGuest(8, 0x1222d0, 0x1de1178)) // __construct_array
            return;
    L1de1178:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143aa0, 0x1de1188)) // Initialize__4CMapFv
            return;
    L1de1188:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143410;
        r[6] = {};
        r[7].ud[0] = 0x18;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1de11ac)) // __construct_array
            return;
    L1de11ac:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1bbb0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x157970;
        r[6] = {};
        r[7].ud[0] = 0xf0;
        r[8].ud[0] = 0xa;
        if (call.callGuest(8, 0x1222d0, 0x1de11d0)) // __construct_array
            return;
    L1de11d0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x143aa0, 0x1de11e0)) // Initialize__4CMapFv
            return;
    L1de11e0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1c520;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0x20;
        if (call.callGuest(8, 0x1222d0, 0x1de1204)) // __construct_array
            return;
    L1de1204:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e020;
        if (call.callGuest(8, 0x161650, 0x1de1214)) // __ct__9CFireOmniFv
            return;
    L1de1214:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e4c0;
        if (call.callGuest(8, 0x157010, 0x1de122c)) // __ct__7CObjectFf
            return;
    L1de122c:
        r[2].ud[0] = 0x2a12b0;
        titleCloudSky(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e59c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1de1254)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1de1254:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e8e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1de1278)) // __construct_array
            return;
    L1de1278:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ece0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1de129c)) // __construct_array
            return;
    L1de129c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1f1c0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1de12c0)) // __construct_array
            return;
    L1de12c0:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e4c0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1de12d8)) // the object's virtual
            return;
    L1de12d8:
        r[4].ud[0] = sx(call.gpRelative(-0x6728));
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x164b20, 0x1de12ec)) // Initialize__12CEffectGroupFP7CEffecti
            return;
    L1de12ec:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de10d0, 0x1de10fc, 0x1de1120, 0x1de1130, 0x1de1154, 0x1de1178, 0x1de1188, 0x1de11ac,
        0x1de11d0, 0x1de11e0, 0x1de1204, 0x1de1214, 0x1de122c, 0x1de1254, 0x1de1278, 0x1de129c, 0x1de12c0, 0x1de12d8,
        0x1de12ec);

    // __sinit_op_b.cpp(): it calls __construct_array, __ct__9CFireOmniFv, __ct__7CObjectFf,
    // __ct__13CTextureAnimeFP13CTexAnimeDatai, __ct__13OBJ_ANIME_SEQFv, __ct__5CWindFv, __ct__10CMapObjectFv.
    DC_OVERLAY_ROUTINE(title, 0x1de1300, "__sinit_op_b.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de132c: goto L1de132c;
        case 0x1de1350: goto L1de1350;
        case 0x1de1360: goto L1de1360;
        case 0x1de1378: goto L1de1378;
        case 0x1de13a0: goto L1de13a0;
        case 0x1de13c4: goto L1de13c4;
        case 0x1de13e8: goto L1de13e8;
        case 0x1de140c: goto L1de140c;
        case 0x1de1424: goto L1de1424;
        case 0x1de1434: goto L1de1434;
        case 0x1de1458: goto L1de1458;
        case 0x1de1468: goto L1de1468;
        case 0x1de148c: goto L1de148c;
        case 0x1de149c: goto L1de149c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1f6b0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x157970;
        r[6] = {};
        r[7].ud[0] = 0xf0;
        r[8].ud[0] = 0x4c;
        if (call.callGuest(8, 0x1222d0, 0x1de132c)) // __construct_array
            return;
    L1de132c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e23df0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x157970;
        r[6] = {};
        r[7].ud[0] = 0xf0;
        r[8].ud[0] = 0x57;
        if (call.callGuest(8, 0x1222d0, 0x1de1350)) // __construct_array
            return;
    L1de1350:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28f80;
        if (call.callGuest(8, 0x161650, 0x1de1360)) // __ct__9CFireOmniFv
            return;
    L1de1360:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28fc0;
        if (call.callGuest(8, 0x157010, 0x1de1378)) // __ct__7CObjectFf
            return;
    L1de1378:
        r[2].ud[0] = 0x2a12b0;
        opKomono(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2909c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1de13a0)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1de13a0:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e293e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1de13c4)) // __construct_array
            return;
    L1de13c4:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e297e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1de13e8)) // __construct_array
            return;
    L1de13e8:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e29cc0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1de140c)) // __construct_array
            return;
    L1de140c:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28fc0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1de1424)) // the object's virtual
            return;
    L1de1424:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a170;
        if (call.callGuest(8, 0x165cb0, 0x1de1434)) // __ct__13OBJ_ANIME_SEQFv
            return;
    L1de1434:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a200;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1de1458)) // __construct_array
            return;
    L1de1458:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a320;
        if (call.callGuest(8, 0x13b5e0, 0x1de1468)) // __ct__5CWindFv
            return;
    L1de1468:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a380;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1222d0, 0x1de148c)) // __construct_array
            return;
    L1de148c:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2aa40;
        if (call.callGuest(8, 0x157970, 0x1de149c)) // __ct__10CMapObjectFv
            return;
    L1de149c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de1300, 0x1de132c, 0x1de1350, 0x1de1360, 0x1de1378, 0x1de13a0, 0x1de13c4, 0x1de13e8,
        0x1de140c, 0x1de1424, 0x1de1434, 0x1de1458, 0x1de1468, 0x1de148c, 0x1de149c);

    // __sinit_op_c.cpp(): it calls __ct__9CFireOmniFv, __construct_array, __ct__5CWindFv, __ct__6CWaterFv,
    // Initialize__12CEffectGroupFP7CEffecti.
    DC_OVERLAY_ROUTINE(title, 0x1de14b0, "__sinit_op_c.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de14c8: goto L1de14c8;
        case 0x1de14ec: goto L1de14ec;
        case 0x1de14fc: goto L1de14fc;
        case 0x1de1520: goto L1de1520;
        case 0x1de1530: goto L1de1530;
        case 0x1de1554: goto L1de1554;
        case 0x1de1578: goto L1de1578;
        case 0x1de158c: goto L1de158c;
        case 0x1de15b0: goto L1de15b0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        if (call.callGuest(8, 0x161650, 0x1de14c8)) // __ct__9CFireOmniFv
            return;
    L1de14c8:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab70;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1de14ec)) // __construct_array
            return;
    L1de14ec:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ac90;
        if (call.callGuest(8, 0x13b5e0, 0x1de14fc)) // __ct__5CWindFv
            return;
    L1de14fc:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2acf0;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x165cb0;
        r[6] = {};
        r[7].ud[0] = 0x90;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1222d0, 0x1de1520)) // __construct_array
            return;
    L1de1520:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        if (call.callGuest(8, 0x1615c0, 0x1de1530)) // __ct__6CWaterFv
            return;
    L1de1530:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b6d0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x157970;
        r[6] = {};
        r[7].ud[0] = 0xf0;
        r[8].ud[0] = 0x4;
        if (call.callGuest(8, 0x1222d0, 0x1de1554)) // __construct_array
            return;
    L1de1554:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ba90;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143460;
        r[6] = {};
        r[7].ud[0] = 0x120;
        r[8].ud[0] = 0x3;
        if (call.callGuest(8, 0x1222d0, 0x1de1578)) // __construct_array
            return;
    L1de1578:
        r[4].ud[0] = sx(call.gpRelative(-0x6618));
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x164b20, 0x1de158c)) // Initialize__12CEffectGroupFP7CEffecti
            return;
    L1de158c:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2bdf0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x1434c0;
        r[6] = {};
        r[7].ud[0] = 0x6c0;
        r[8].ud[0] = 0x3;
        if (call.callGuest(8, 0x1222d0, 0x1de15b0)) // __construct_array
            return;
    L1de15b0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de14b0, 0x1de14c8, 0x1de14ec, 0x1de14fc, 0x1de1520, 0x1de1530, 0x1de1554, 0x1de1578,
        0x1de158c, 0x1de15b0);

    // __sinit_op_d.cpp(): it calls __ct__5CWindFv, __ct__7CObjectFf, __ct__13CTextureAnimeFP13CTexAnimeDatai,
    // __construct_array.
    DC_OVERLAY_ROUTINE(title, 0x1de15c0, "__sinit_op_d.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de15d8: goto L1de15d8;
        case 0x1de15f0: goto L1de15f0;
        case 0x1de1618: goto L1de1618;
        case 0x1de163c: goto L1de163c;
        case 0x1de1660: goto L1de1660;
        case 0x1de1684: goto L1de1684;
        case 0x1de169c: goto L1de169c;
        case 0x1de16a8: goto L1de16a8;
        case 0x1de16f8: goto L1de16f8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2d280;
        if (call.callGuest(8, 0x13b5e0, 0x1de15d8)) // __ct__5CWindFv
            return;
    L1de15d8:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2d2e0;
        if (call.callGuest(8, 0x157010, 0x1de15f0)) // __ct__7CObjectFf
            return;
    L1de15f0:
        r[2].ud[0] = 0x2a12b0;
        titleEffect(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2d3bc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1de1618)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1de1618:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2d700;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1de163c)) // __construct_array
            return;
    L1de163c:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2db00;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1de1660)) // __construct_array
            return;
    L1de1660:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2dfe0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1de1684)) // __construct_array
            return;
    L1de1684:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2d2e0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1de169c)) // the object's virtual
            return;
    L1de169c:
        r[5] = {};
        goto L1de16f8;
    L1de16a8:
        r[4].ud[0] = sx(r[0].uw[0] - r[5].uw[0]);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = 0x1e2e5d0;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        f[0] = r[5].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, call.gpRelative(-0x7c7c)); // 0x2A1B74, in .data
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x43000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x1e2e620;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1de16f8:
        r[3].ud[0] = sd(r[5].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1de16a8))
                return;
            goto L1de16a8;
        }
        r[3].ud[0] = 0x43000000;
        seireiKing(call.ram).ripple128 = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de15c0, 0x1de15d8, 0x1de15f0, 0x1de1618, 0x1de163c, 0x1de1660, 0x1de1684, 0x1de169c,
        0x1de16a8, 0x1de16f8);

    // __sinit_rushmovi.cpp(): it calls __ct__13CCameraFollowFffff, __register_global_object, __ct__9CFireOmniFv,
    // __ct__5CWindFv, __ct__6CWaterFv, __ct__14CDataAlloc2<1>Fi, __construct_array, __ct__10CRunEffectFv.
    DC_OVERLAY_ROUTINE(title, 0x1de1720, "__sinit_rushmovi.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1de1754: goto L1de1754;
        case 0x1de1770: goto L1de1770;
        case 0x1de1780: goto L1de1780;
        case 0x1de1790: goto L1de1790;
        case 0x1de17a0: goto L1de17a0;
        case 0x1de17b4: goto L1de17b4;
        case 0x1de17d8: goto L1de17d8;
        case 0x1de17ec: goto L1de17ec;
        case 0x1de1800: goto L1de1800;
        case 0x1de1814: goto L1de1814;
        case 0x1de1838: goto L1de1838;
        case 0x1de1848: goto L1de1848;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x41000000;
        f[15] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e680;
        if (call.callGuest(8, 0x124bf0, 0x1de1754)) // __ct__13CCameraFollowFffff
            return;
    L1de1754:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1e30000;
        r[6].ud[0] = 0x1e2e670;
        if (call.callGuest(8, 0x122930, 0x1de1770)) // __register_global_object
            return;
    L1de1770:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e980;
        if (call.callGuest(8, 0x161650, 0x1de1780)) // __ct__9CFireOmniFv
            return;
    L1de1780:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccc0;
        if (call.callGuest(8, 0x13b5e0, 0x1de1790)) // __ct__5CWindFv
            return;
    L1de1790:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3ccf0;
        if (call.callGuest(8, 0x1615c0, 0x1de17a0)) // __ct__6CWaterFv
            return;
    L1de17a0:
        r[2].ud[0] = 0x1e40000;
        r[4].ud[0] = 0x1e3d020;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de17b4)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de17b4:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e4c3f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x4;
        if (call.callGuest(8, 0x1222d0, 0x1de17d8)) // __construct_array
            return;
    L1de17d8:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e50ac0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de17ec)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de17ec:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e50ad0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de1800)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de1800:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e50ae0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1de1814)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1de1814:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e50af0;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x1e;
        if (call.callGuest(8, 0x1222d0, 0x1de1838)) // __construct_array
            return;
    L1de1838:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e51540;
        if (call.callGuest(8, 0x1639f0, 0x1de1848)) // __ct__10CRunEffectFv
            return;
    L1de1848:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1de1720, 0x1de1754, 0x1de1770, 0x1de1780, 0x1de1790, 0x1de17a0, 0x1de17b4, 0x1de17d8,
        0x1de17ec, 0x1de1800, 0x1de1814, 0x1de1838, 0x1de1848);

    // __sinit_gameloop.cpp(): it calls __ct__13CCameraFollowFffff, __register_global_object, __ct__9CFireOmniFv,
    // __ct__6CWaterFv, __construct_array, __ct__7CObjectFf, __ct__13CTextureAnimeFP13CTexAnimeDatai,
    // __ct__10CRunEffectFv, __ct__5CWindFv, __ct__6ClsMesFv, __ct__14CDataAlloc2<1>Fi.
    DC_OVERLAY_ROUTINE(dun, 0x1dc3580, "__sinit_gameloop.cpp", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dc35b4: goto L1dc35b4;
        case 0x1dc35d0: goto L1dc35d0;
        case 0x1dc35fc: goto L1dc35fc;
        case 0x1dc3618: goto L1dc3618;
        case 0x1dc3628: goto L1dc3628;
        case 0x1dc3638: goto L1dc3638;
        case 0x1dc365c: goto L1dc365c;
        case 0x1dc366c: goto L1dc366c;
        case 0x1dc367c: goto L1dc367c;
        case 0x1dc36a0: goto L1dc36a0;
        case 0x1dc36c4: goto L1dc36c4;
        case 0x1dc36e8: goto L1dc36e8;
        case 0x1dc370c: goto L1dc370c;
        case 0x1dc3730: goto L1dc3730;
        case 0x1dc3754: goto L1dc3754;
        case 0x1dc376c: goto L1dc376c;
        case 0x1dc3794: goto L1dc3794;
        case 0x1dc37b8: goto L1dc37b8;
        case 0x1dc37dc: goto L1dc37dc;
        case 0x1dc3800: goto L1dc3800;
        case 0x1dc3818: goto L1dc3818;
        case 0x1dc383c: goto L1dc383c;
        case 0x1dc3854: goto L1dc3854;
        case 0x1dc387c: goto L1dc387c;
        case 0x1dc38a0: goto L1dc38a0;
        case 0x1dc38c4: goto L1dc38c4;
        case 0x1dc38e8: goto L1dc38e8;
        case 0x1dc3900: goto L1dc3900;
        case 0x1dc3924: goto L1dc3924;
        case 0x1dc393c: goto L1dc393c;
        case 0x1dc3964: goto L1dc3964;
        case 0x1dc3988: goto L1dc3988;
        case 0x1dc39ac: goto L1dc39ac;
        case 0x1dc39d0: goto L1dc39d0;
        case 0x1dc39e8: goto L1dc39e8;
        case 0x1dc3a00: goto L1dc3a00;
        case 0x1dc3a28: goto L1dc3a28;
        case 0x1dc3a4c: goto L1dc3a4c;
        case 0x1dc3a70: goto L1dc3a70;
        case 0x1dc3a94: goto L1dc3a94;
        case 0x1dc3aac: goto L1dc3aac;
        case 0x1dc3ac4: goto L1dc3ac4;
        case 0x1dc3aec: goto L1dc3aec;
        case 0x1dc3b10: goto L1dc3b10;
        case 0x1dc3b34: goto L1dc3b34;
        case 0x1dc3b58: goto L1dc3b58;
        case 0x1dc3b70: goto L1dc3b70;
        case 0x1dc3b88: goto L1dc3b88;
        case 0x1dc3bb0: goto L1dc3bb0;
        case 0x1dc3bd4: goto L1dc3bd4;
        case 0x1dc3bf8: goto L1dc3bf8;
        case 0x1dc3c1c: goto L1dc3c1c;
        case 0x1dc3c34: goto L1dc3c34;
        case 0x1dc3c4c: goto L1dc3c4c;
        case 0x1dc3c74: goto L1dc3c74;
        case 0x1dc3c98: goto L1dc3c98;
        case 0x1dc3cbc: goto L1dc3cbc;
        case 0x1dc3ce0: goto L1dc3ce0;
        case 0x1dc3cf8: goto L1dc3cf8;
        case 0x1dc3d1c: goto L1dc3d1c;
        case 0x1dc3d34: goto L1dc3d34;
        case 0x1dc3d5c: goto L1dc3d5c;
        case 0x1dc3d80: goto L1dc3d80;
        case 0x1dc3da4: goto L1dc3da4;
        case 0x1dc3dc8: goto L1dc3dc8;
        case 0x1dc3de0: goto L1dc3de0;
        case 0x1dc3df8: goto L1dc3df8;
        case 0x1dc3e20: goto L1dc3e20;
        case 0x1dc3e44: goto L1dc3e44;
        case 0x1dc3e68: goto L1dc3e68;
        case 0x1dc3e8c: goto L1dc3e8c;
        case 0x1dc3ea4: goto L1dc3ea4;
        case 0x1dc3ec8: goto L1dc3ec8;
        case 0x1dc3ee0: goto L1dc3ee0;
        case 0x1dc3f08: goto L1dc3f08;
        case 0x1dc3f2c: goto L1dc3f2c;
        case 0x1dc3f50: goto L1dc3f50;
        case 0x1dc3f74: goto L1dc3f74;
        case 0x1dc3f8c: goto L1dc3f8c;
        case 0x1dc3fa4: goto L1dc3fa4;
        case 0x1dc3fcc: goto L1dc3fcc;
        case 0x1dc3ff0: goto L1dc3ff0;
        case 0x1dc4014: goto L1dc4014;
        case 0x1dc4038: goto L1dc4038;
        case 0x1dc4050: goto L1dc4050;
        case 0x1dc4068: goto L1dc4068;
        case 0x1dc4090: goto L1dc4090;
        case 0x1dc40b4: goto L1dc40b4;
        case 0x1dc40d8: goto L1dc40d8;
        case 0x1dc40fc: goto L1dc40fc;
        case 0x1dc4114: goto L1dc4114;
        case 0x1dc4124: goto L1dc4124;
        case 0x1dc4134: goto L1dc4134;
        case 0x1dc4144: goto L1dc4144;
        case 0x1dc4154: goto L1dc4154;
        case 0x1dc4164: goto L1dc4164;
        case 0x1dc4174: goto L1dc4174;
        case 0x1dc4184: goto L1dc4184;
        case 0x1dc419c: goto L1dc419c;
        case 0x1dc41d0: goto L1dc41d0;
        case 0x1dc41f4: goto L1dc41f4;
        case 0x1dc4218: goto L1dc4218;
        case 0x1dc4230: goto L1dc4230;
        case 0x1dc4254: goto L1dc4254;
        case 0x1dc4278: goto L1dc4278;
        case 0x1dc429c: goto L1dc429c;
        case 0x1dc42b0: goto L1dc42b0;
        case 0x1dc42c4: goto L1dc42c4;
        case 0x1dc42d8: goto L1dc42d8;
        case 0x1dc42ec: goto L1dc42ec;
        case 0x1dc4300: goto L1dc4300;
        case 0x1dc4314: goto L1dc4314;
        case 0x1dc4328: goto L1dc4328;
        case 0x1dc433c: goto L1dc433c;
        case 0x1dc4350: goto L1dc4350;
        case 0x1dc4364: goto L1dc4364;
        case 0x1dc4388: goto L1dc4388;
        case 0x1dc43ac: goto L1dc43ac;
        case 0x1dc43c0: goto L1dc43c0;
        case 0x1dc43d4: goto L1dc43d4;
        case 0x1dc43e8: goto L1dc43e8;
        case 0x1dc43fc: goto L1dc43fc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x41000000;
        f[15] = r[2].uw[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc45e0;
        if (call.callGuest(8, 0x124bf0, 0x1dc35b4)) // __ct__13CCameraFollowFffff
            return;
    L1dc35b4:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc45d0;
        if (call.callGuest(8, 0x122930, 0x1dc35d0)) // __register_global_object
            return;
    L1dc35d0:
        r[2].ud[0] = 0x42700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41a00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[15] = r[2].uw[0];
        f[14] = 0;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124bf0, 0x1dc35fc)) // __ct__13CCameraFollowFffff
            return;
    L1dc35fc:
        r[4] = r[2];
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = 0x124c80;
        r[2].ud[0] = 0x1dc0000;
        r[6].ud[0] = 0x1dc48d0;
        if (call.callGuest(8, 0x122930, 0x1dc3618)) // __register_global_object
            return;
    L1dc3618:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4c30;
        if (call.callGuest(8, 0x161650, 0x1dc3628)) // __ct__9CFireOmniFv
            return;
    L1dc3628:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4c70;
        if (call.callGuest(8, 0x1615c0, 0x1dc3638)) // __ct__6CWaterFv
            return;
    L1dc3638:
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd09d0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143500;
        r[6] = {};
        r[7].ud[0] = 0x1330;
        r[8].ud[0] = 0x4;
        if (call.callGuest(8, 0x1222d0, 0x1dc365c)) // __construct_array
            return;
    L1dc365c:
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd5740;
        if (call.callGuest(8, 0x161650, 0x1dc366c)) // __ct__9CFireOmniFv
            return;
    L1dc366c:
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd5780;
        if (call.callGuest(8, 0x1615c0, 0x1dc367c)) // __ct__6CWaterFv
            return;
    L1dc367c:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de14e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143500;
        r[6] = {};
        r[7].ud[0] = 0x1330;
        r[8].ud[0] = 0x4;
        if (call.callGuest(8, 0x1222d0, 0x1dc36a0)) // __construct_array
            return;
    L1dc36a0:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1de6200;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1222d0, 0x1dc36c4)) // __construct_array
            return;
    L1dc36c4:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df8870;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x1b;
        if (call.callGuest(8, 0x1222d0, 0x1dc36e8)) // __construct_array
            return;
    L1dc36e8:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e184a0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x30;
        if (call.callGuest(8, 0x1222d0, 0x1dc370c)) // __construct_array
            return;
    L1dc370c:
        r[2].ud[0] = 0x1e50000;
        r[4].ud[0] = 0x1e4d5a0;
        r[2].ud[0] = 0x240000;
        r[5].ud[0] = 0x23d940;
        r[6] = {};
        r[7].ud[0] = 0x48;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1dc3730)) // __construct_array
            return;
    L1dc3730:
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e5b380;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143680;
        r[6] = {};
        r[7].ud[0] = r[0].ud[0] | 0xa160;
        r[8].ud[0] = 0x5;
        if (call.callGuest(8, 0x1222d0, 0x1dc3754)) // __construct_array
            return;
    L1dc3754:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8da70;
        if (call.callGuest(8, 0x157010, 0x1dc376c)) // __ct__7CObjectFf
            return;
    L1dc376c:
        r[2].ud[0] = 0x2a12b0;
        charaMainEffect(call.ram).charaVtable = r[2].uw[0];
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8db4c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3794)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3794:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8de90;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc37b8)) // __construct_array
            return;
    L1dc37b8:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8e290;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc37dc)) // __construct_array
            return;
    L1dc37dc:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8e770;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3800)) // __construct_array
            return;
    L1dc3800:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8da70;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3818)) // the object's virtual
            return;
    L1dc3818:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e8ec20;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc383c)) // __construct_array
            return;
    L1dc383c:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e97bd0;
        if (call.callGuest(8, 0x157010, 0x1dc3854)) // __ct__7CObjectFf
            return;
    L1dc3854:
        r[2].ud[0] = 0x2a12b0;
        charaMainEffectCrash(call.ram).charaVtable = r[2].uw[0];
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e97cac;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc387c)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc387c:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e97ff0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc38a0)) // __construct_array
            return;
    L1dc38a0:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1e983f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc38c4)) // __construct_array
            return;
    L1dc38c4:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1e988d0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc38e8)) // __construct_array
            return;
    L1dc38e8:
        r[2].ud[0] = 0x1e90000;
        r[4].ud[0] = 0x1e97bd0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3900)) // the object's virtual
            return;
    L1dc3900:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1e98d80;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3924)) // __construct_array
            return;
    L1dc3924:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea1d20;
        if (call.callGuest(8, 0x157010, 0x1dc393c)) // __ct__7CObjectFf
            return;
    L1dc393c:
        r[2].ud[0] = 0x2a12b0;
        charaMain(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea1dfc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3964)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3964:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea2140;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3988)) // __construct_array
            return;
    L1dc3988:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea2540;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc39ac)) // __construct_array
            return;
    L1dc39ac:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea2a20;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc39d0)) // __construct_array
            return;
    L1dc39d0:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea1d20;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc39e8)) // the object's virtual
            return;
    L1dc39e8:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea2ed0;
        if (call.callGuest(8, 0x157010, 0x1dc3a00)) // __ct__7CObjectFf
            return;
    L1dc3a00:
        r[2].ud[0] = 0x2a12b0;
        charaHand(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea2fac;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3a28)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3a28:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea32f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3a4c)) // __construct_array
            return;
    L1dc3a4c:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea36f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3a70)) // __construct_array
            return;
    L1dc3a70:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea3bd0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3a94)) // __construct_array
            return;
    L1dc3a94:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea2ed0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3aac)) // the object's virtual
            return;
    L1dc3aac:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4080;
        if (call.callGuest(8, 0x157010, 0x1dc3ac4)) // __ct__7CObjectFf
            return;
    L1dc3ac4:
        r[2].ud[0] = 0x2a12b0;
        mainWeapon(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea415c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3aec)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3aec:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea44a0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3b10)) // __construct_array
            return;
    L1dc3b10:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea48a0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3b34)) // __construct_array
            return;
    L1dc3b34:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4d80;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3b58)) // __construct_array
            return;
    L1dc3b58:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4080;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3b70)) // the object's virtual
            return;
    L1dc3b70:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5230;
        if (call.callGuest(8, 0x157010, 0x1dc3b88)) // __ct__7CObjectFf
            return;
    L1dc3b88:
        r[2].ud[0] = 0x2a12b0;
        dunDefaultWeapon(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea530c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3bb0)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3bb0:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5650;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3bd4)) // __construct_array
            return;
    L1dc3bd4:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5a50;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3bf8)) // __construct_array
            return;
    L1dc3bf8:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5f30;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3c1c)) // __construct_array
            return;
    L1dc3c1c:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5230;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3c34)) // the object's virtual
            return;
    L1dc3c34:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea63e0;
        if (call.callGuest(8, 0x157010, 0x1dc3c4c)) // __ct__7CObjectFf
            return;
    L1dc3c4c:
        r[2].ud[0] = 0x2a12b0;
        crashWeapon(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea64bc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3c74)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3c74:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea6800;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3c98)) // __construct_array
            return;
    L1dc3c98:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea6c00;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3cbc)) // __construct_array
            return;
    L1dc3cbc:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea70e0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3ce0)) // __construct_array
            return;
    L1dc3ce0:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea63e0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3cf8)) // the object's virtual
            return;
    L1dc3cf8:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1ea8460;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156a70;
        r[6] = {};
        r[7].ud[0] = 0x14a0;
        r[8].ud[0] = 0x6;
        if (call.callGuest(8, 0x1222d0, 0x1dc3d1c)) // __construct_array
            return;
    L1dc3d1c:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0020;
        if (call.callGuest(8, 0x157010, 0x1dc3d34)) // __ct__7CObjectFf
            return;
    L1dc3d34:
        r[2].ud[0] = 0x2a12b0;
        waterSplash(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb00fc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3d5c)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3d5c:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0440;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3d80)) // __construct_array
            return;
    L1dc3d80:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0840;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3da4)) // __construct_array
            return;
    L1dc3da4:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0d20;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3dc8)) // __construct_array
            return;
    L1dc3dc8:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0020;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3de0)) // the object's virtual
            return;
    L1dc3de0:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb11d0;
        if (call.callGuest(8, 0x157010, 0x1dc3df8)) // __ct__7CObjectFf
            return;
    L1dc3df8:
        r[2].ud[0] = 0x2a12b0;
        trapCircle(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb12ac;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3e20)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3e20:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb15f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3e44)) // __construct_array
            return;
    L1dc3e44:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb19f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3e68)) // __construct_array
            return;
    L1dc3e68:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb1ed0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3e8c)) // __construct_array
            return;
    L1dc3e8c:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb11d0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3ea4)) // the object's virtual
            return;
    L1dc3ea4:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb2380;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1dc3ec8)) // __construct_array
            return;
    L1dc3ec8:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb2900;
        if (call.callGuest(8, 0x157010, 0x1dc3ee0)) // __ct__7CObjectFf
            return;
    L1dc3ee0:
        r[2].ud[0] = 0x2a12b0;
        escapeEffect(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb29dc;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3f08)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3f08:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb2d20;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3f2c)) // __construct_array
            return;
    L1dc3f2c:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3120;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3f50)) // __construct_array
            return;
    L1dc3f50:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3600;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc3f74)) // __construct_array
            return;
    L1dc3f74:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb2900;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc3f8c)) // the object's virtual
            return;
    L1dc3f8c:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3ad0;
        if (call.callGuest(8, 0x157010, 0x1dc3fa4)) // __ct__7CObjectFf
            return;
    L1dc3fa4:
        r[2].ud[0] = 0x2a12b0;
        newChangeFx(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3bac;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc3fcc)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc3fcc:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3ef0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc3ff0)) // __construct_array
            return;
    L1dc3ff0:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb42f0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc4014)) // __construct_array
            return;
    L1dc4014:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb47d0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc4038)) // __construct_array
            return;
    L1dc4038:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb3ad0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc4050)) // the object's virtual
            return;
    L1dc4050:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb4ca0;
        if (call.callGuest(8, 0x157010, 0x1dc4068)) // __ct__7CObjectFf
            return;
    L1dc4068:
        r[2].ud[0] = 0x2a12b0;
        shortAtraEffect(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb4d7c;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc4090)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc4090:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb50c0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc40b4)) // __construct_array
            return;
    L1dc40b4:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb54c0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 0x8;
        if (call.callGuest(8, 0x1222d0, 0x1dc40d8)) // __construct_array
            return;
    L1dc40d8:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb59a0;
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 0x2;
        if (call.callGuest(8, 0x1222d0, 0x1dc40fc)) // __construct_array
            return;
    L1dc40fc:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb4ca0;
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1dc4114)) // the object's virtual
            return;
    L1dc4114:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb6310;
        if (call.callGuest(8, 0x1639f0, 0x1dc4124)) // __ct__10CRunEffectFv
            return;
    L1dc4124:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb63e0;
        if (call.callGuest(8, 0x13b5e0, 0x1dc4134)) // __ct__5CWindFv
            return;
    L1dc4134:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb6420;
        if (call.callGuest(8, 0x14d7c0, 0x1dc4144)) // __ct__6ClsMesFv
            return;
    L1dc4144:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb7be0;
        if (call.callGuest(8, 0x14d7c0, 0x1dc4154)) // __ct__6ClsMesFv
            return;
    L1dc4154:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1eb93a0;
        if (call.callGuest(8, 0x14d7c0, 0x1dc4164)) // __ct__6ClsMesFv
            return;
    L1dc4164:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebab60;
        if (call.callGuest(8, 0x14d7c0, 0x1dc4174)) // __ct__6ClsMesFv
            return;
    L1dc4174:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebc320;
        if (call.callGuest(8, 0x14d7c0, 0x1dc4184)) // __ct__6ClsMesFv
            return;
    L1dc4184:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebdae0;
        if (call.callGuest(8, 0x157010, 0x1dc419c)) // __ct__7CObjectFf
            return;
    L1dc419c:
        r[2].ud[0] = 0x2a1720;
        weaponCrashEffect(call.ram).vtable = r[2].uw[0];
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ebe140;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x1436e0;
        r[6] = {};
        r[7].ud[0] = 0x660;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1dc41d0)) // __construct_array
            return;
    L1dc41d0:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = 0x1ec5130;
        r[2].ud[0] = 0x130000;
        r[5].ud[0] = 0x12a1c0;
        r[6] = {};
        r[7].ud[0] = 0x260;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x1222d0, 0x1dc41f4)) // __construct_array
            return;
    L1dc41f4:
        r[2].ud[0] = 0x1ed0000;
        r[4].ud[0] = 0x1ec8940;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143680;
        r[6] = {};
        r[7].ud[0] = r[0].ud[0] | 0xa160;
        r[8].ud[0] = 0x5;
        if (call.callGuest(8, 0x1222d0, 0x1dc4218)) // __construct_array
            return;
    L1dc4218:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f00150;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x1dc4230)) // __ct__13CTextureAnimeFP13CTexAnimeDatai
            return;
    L1dc4230:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f00340;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x60;
        if (call.callGuest(8, 0x1222d0, 0x1dc4254)) // __construct_array
            return;
    L1dc4254:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f02440;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x1222d0, 0x1dc4278)) // __construct_array
            return;
    L1dc4278:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f05040;
        r[2].ud[0] = 0x160000;
        r[5].ud[0] = 0x1670a0;
        r[6] = {};
        r[7].ud[0] = 0x58;
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x1222d0, 0x1dc429c)) // __construct_array
            return;
    L1dc429c:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06640;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc42b0)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc42b0:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06650;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc42c4)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc42c4:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06660;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc42d8)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc42d8:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06670;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc42ec)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc42ec:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06680;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc4300)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc4300:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06690;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc4314)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc4314:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066a0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc4328)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc4328:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066b0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc433c)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc433c:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066c0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc4350)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc4350:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066d0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc4364)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc4364:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f066e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143820;
        r[6] = {};
        r[7].ud[0] = 0x10;
        r[8] = r[7];
        if (call.callGuest(8, 0x1222d0, 0x1dc4388)) // __construct_array
            return;
    L1dc4388:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f067e0;
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143820;
        r[6] = {};
        r[7].ud[0] = 0x10;
        r[8].ud[0] = 0x6;
        if (call.callGuest(8, 0x1222d0, 0x1dc43ac)) // __construct_array
            return;
    L1dc43ac:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06840;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc43c0)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc43c0:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06850;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc43d4)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc43d4:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06860;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc43e8)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc43e8:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1f06870;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x127b40, 0x1dc43fc)) // __ct__14CDataAlloc2<1>Fi
            return;
    L1dc43fc:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc3580, 0x1dc35b4, 0x1dc35d0, 0x1dc35fc, 0x1dc3618, 0x1dc3628, 0x1dc3638, 0x1dc365c,
        0x1dc366c, 0x1dc367c, 0x1dc36a0, 0x1dc36c4, 0x1dc36e8, 0x1dc370c, 0x1dc3730, 0x1dc3754, 0x1dc376c, 0x1dc3794,
        0x1dc37b8, 0x1dc37dc, 0x1dc3800, 0x1dc3818, 0x1dc383c, 0x1dc3854, 0x1dc387c, 0x1dc38a0, 0x1dc38c4, 0x1dc38e8,
        0x1dc3900, 0x1dc3924, 0x1dc393c, 0x1dc3964, 0x1dc3988, 0x1dc39ac, 0x1dc39d0, 0x1dc39e8, 0x1dc3a00, 0x1dc3a28,
        0x1dc3a4c, 0x1dc3a70, 0x1dc3a94, 0x1dc3aac, 0x1dc3ac4, 0x1dc3aec, 0x1dc3b10, 0x1dc3b34, 0x1dc3b58, 0x1dc3b70,
        0x1dc3b88, 0x1dc3bb0, 0x1dc3bd4, 0x1dc3bf8, 0x1dc3c1c, 0x1dc3c34, 0x1dc3c4c, 0x1dc3c74, 0x1dc3c98, 0x1dc3cbc,
        0x1dc3ce0, 0x1dc3cf8, 0x1dc3d1c, 0x1dc3d34, 0x1dc3d5c, 0x1dc3d80, 0x1dc3da4, 0x1dc3dc8, 0x1dc3de0, 0x1dc3df8,
        0x1dc3e20, 0x1dc3e44, 0x1dc3e68, 0x1dc3e8c, 0x1dc3ea4, 0x1dc3ec8, 0x1dc3ee0, 0x1dc3f08, 0x1dc3f2c, 0x1dc3f50,
        0x1dc3f74, 0x1dc3f8c, 0x1dc3fa4, 0x1dc3fcc, 0x1dc3ff0, 0x1dc4014, 0x1dc4038, 0x1dc4050, 0x1dc4068, 0x1dc4090,
        0x1dc40b4, 0x1dc40d8, 0x1dc40fc, 0x1dc4114, 0x1dc4124, 0x1dc4134, 0x1dc4144, 0x1dc4154, 0x1dc4164, 0x1dc4174,
        0x1dc4184, 0x1dc419c, 0x1dc41d0, 0x1dc41f4, 0x1dc4218, 0x1dc4230, 0x1dc4254, 0x1dc4278, 0x1dc429c, 0x1dc42b0,
        0x1dc42c4, 0x1dc42d8, 0x1dc42ec, 0x1dc4300, 0x1dc4314, 0x1dc4328, 0x1dc433c, 0x1dc4350, 0x1dc4364, 0x1dc4388,
        0x1dc43ac, 0x1dc43c0, 0x1dc43d4, 0x1dc43e8, 0x1dc43fc);
}
