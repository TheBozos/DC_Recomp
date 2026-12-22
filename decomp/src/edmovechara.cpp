// The town editor's player move (EdMoveChara): its statics and its range left guest RAM for the native world
// (world.h: edMove...).
#include "dc/decomp/ps2float.h"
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void EdMoveChara(): one frame of the player in the town editor: the pad's sticks and buttons move and turn
    // the player (AngleInterpolate, AngleLimit, CheckHit against the ground's polygons, the event polygons), the
    // camera follows (its height, distance and angle; CameraAutoMove), the near villager is found for a talk
    // (EdSearchNearNPC, EdTalkModeInit), the view mode and the map flags; the fishing: the rod's line, float and
    // hook (FishLine..., FishingGetWaterLevel, FishPullHook), the catch's file read in the background, its message
    // and the pad's vibration; the footsteps' sounds by the stride. Its function statics, each with its guard byte,
    // and the range left guest RAM for the native world (world.h: edMove...).
    DC_ROUTINE(0x16a160, "EdMoveChara__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xc0}, {30, 0xb0}, {23, 0xa0}, {22, 0x90},
                                                                    {21, 0x80}, {20, 0x70}, {19, 0x60}, {18, 0x50},
                                                                    {17, 0x40}, {16, 0x30}};
        switch (call.from)
        {
        case 0x16a240: goto L16a240;
        case 0x16a258: goto L16a258;
        case 0x16a278: goto L16a278;
        case 0x16a284: goto L16a284;
        case 0x16a290: goto L16a290;
        case 0x16a2c8: goto L16a2c8;
        case 0x16a338: goto L16a338;
        case 0x16a348: goto L16a348;
        case 0x16a35c: goto L16a35c;
        case 0x16a36c: goto L16a36c;
        case 0x16a3bc: goto L16a3bc;
        case 0x16a43c: goto L16a43c;
        case 0x16a4dc: goto L16a4dc;
        case 0x16a4f4: goto L16a4f4;
        case 0x16a518: goto L16a518;
        case 0x16a548: goto L16a548;
        case 0x16a564: goto L16a564;
        case 0x16a5e4: goto L16a5e4;
        case 0x16a5f0: goto L16a5f0;
        case 0x16a600: goto L16a600;
        case 0x16a640: goto L16a640;
        case 0x16a6c8: goto L16a6c8;
        case 0x16a710: goto L16a710;
        case 0x16a730: goto L16a730;
        case 0x16a73c: goto L16a73c;
        case 0x16a758: goto L16a758;
        case 0x16a784: goto L16a784;
        case 0x16a810: goto L16a810;
        case 0x16a838: goto L16a838;
        case 0x16a7e8: goto L16a7e8;
        case 0x16a884: goto L16a884;
        case 0x16a8b0: goto L16a8b0;
        case 0x16a940: goto L16a940;
        case 0x16a8c0: goto L16a8c0;
        case 0x16a974: goto L16a974;
        case 0x16a98c: goto L16a98c;
        case 0x16a9c0: goto L16a9c0;
        case 0x16aa08: goto L16aa08;
        case 0x16aa34: goto L16aa34;
        case 0x16aa58: goto L16aa58;
        case 0x16aa94: goto L16aa94;
        case 0x16aaac: goto L16aaac;
        case 0x16ab20: goto L16ab20;
        case 0x16ab68: goto L16ab68;
        case 0x16ac14: goto L16ac14;
        case 0x16ac8c: goto L16ac8c;
        case 0x16ac9c: goto L16ac9c;
        case 0x16ad24: goto L16ad24;
        case 0x16ad40: goto L16ad40;
        case 0x16ad5c: goto L16ad5c;
        case 0x16ad80: goto L16ad80;
        case 0x16ad90: goto L16ad90;
        case 0x16ada0: goto L16ada0;
        case 0x16adb0: goto L16adb0;
        case 0x16add0: goto L16add0;
        case 0x16ae6c: goto L16ae6c;
        case 0x16ae7c: goto L16ae7c;
        case 0x16ae90: goto L16ae90;
        case 0x16aea4: goto L16aea4;
        case 0x16aeb4: goto L16aeb4;
        case 0x16aecc: goto L16aecc;
        case 0x16aee0: goto L16aee0;
        case 0x16af58: goto L16af58;
        case 0x16af78: goto L16af78;
        case 0x16afa0: goto L16afa0;
        case 0x16afbc: goto L16afbc;
        case 0x16afd0: goto L16afd0;
        case 0x16afe8: goto L16afe8;
        case 0x16aff8: goto L16aff8;
        case 0x16b00c: goto L16b00c;
        case 0x16b02c: goto L16b02c;
        case 0x16b044: goto L16b044;
        case 0x16b054: goto L16b054;
        case 0x16b0c0: goto L16b0c0;
        case 0x16b0d4: goto L16b0d4;
        case 0x16b100: goto L16b100;
        case 0x16b118: goto L16b118;
        case 0x16b12c: goto L16b12c;
        case 0x16b150: goto L16b150;
        case 0x16b17c: goto L16b17c;
        case 0x16b18c: goto L16b18c;
        case 0x16b1b0: goto L16b1b0;
        case 0x16b1cc: goto L16b1cc;
        case 0x16b214: goto L16b214;
        case 0x16b22c: goto L16b22c;
        case 0x16b240: goto L16b240;
        case 0x16b264: goto L16b264;
        case 0x16b290: goto L16b290;
        case 0x16b2a0: goto L16b2a0;
        case 0x16b2c4: goto L16b2c4;
        case 0x16b2e0: goto L16b2e0;
        case 0x16b340: goto L16b340;
        case 0x16b350: goto L16b350;
        case 0x16b324: goto L16b324;
        case 0x16b3c4: goto L16b3c4;
        case 0x16b3d4: goto L16b3d4;
        case 0x16b420: goto L16b420;
        case 0x16b440: goto L16b440;
        case 0x16b490: goto L16b490;
        case 0x16b4c4: goto L16b4c4;
        case 0x16b504: goto L16b504;
        case 0x16b514: goto L16b514;
        case 0x16b540: goto L16b540;
        case 0x16b550: goto L16b550;
        case 0x16b594: goto L16b594;
        case 0x16b5a8: goto L16b5a8;
        case 0x16b5e4: goto L16b5e4;
        case 0x16b60c: goto L16b60c;
        case 0x16b6b0: goto L16b6b0;
        case 0x16b6bc: goto L16b6bc;
        case 0x16b6e8: goto L16b6e8;
        case 0x16b72c: goto L16b72c;
        case 0x16b740: goto L16b740;
        case 0x16b74c: goto L16b74c;
        case 0x16b75c: goto L16b75c;
        case 0x16b76c: goto L16b76c;
        case 0x16b7b0: goto L16b7b0;
        case 0x16b7c8: goto L16b7c8;
        case 0x16b7e8: goto L16b7e8;
        case 0x16b7f4: goto L16b7f4;
        case 0x16b810: goto L16b810;
        case 0x16b83c: goto L16b83c;
        case 0x16b854: goto L16b854;
        case 0x16b88c: goto L16b88c;
        case 0x16b8c4: goto L16b8c4;
        case 0x16b8f0: goto L16b8f0;
        case 0x16b908: goto L16b908;
        case 0x16b924: goto L16b924;
        case 0x16b93c: goto L16b93c;
        case 0x16b954: goto L16b954;
        case 0x16b974: goto L16b974;
        case 0x16b99c: goto L16b99c;
        case 0x16b9a8: goto L16b9a8;
        case 0x16b9c8: goto L16b9c8;
        case 0x16b9f0: goto L16b9f0;
        case 0x16baac: goto L16baac;
        case 0x16bb40: goto L16bb40;
        case 0x16bbb8: goto L16bbb8;
        case 0x16bbd4: goto L16bbd4;
        case 0x16bbec: goto L16bbec;
        case 0x16bc14: goto L16bc14;
        case 0x16bc3c: goto L16bc3c;
        case 0x16bc5c: goto L16bc5c;
        case 0x16bc68: goto L16bc68;
        case 0x16bc90: goto L16bc90;
        case 0x16bce4: goto L16bce4;
        case 0x16bcf8: goto L16bcf8;
        case 0x16bd2c: goto L16bd2c;
        case 0x16bd78: goto L16bd78;
        case 0x16bdb4: goto L16bdb4;
        case 0x16bdc0: goto L16bdc0;
        case 0x16bdd0: goto L16bdd0;
        case 0x16bddc: goto L16bddc;
        case 0x16bdec: goto L16bdec;
        case 0x16be00: goto L16be00;
        case 0x16be24: goto L16be24;
        case 0x16be50: goto L16be50;
        case 0x16be9c: goto L16be9c;
        case 0x16befc: goto L16befc;
        case 0x16bf14: goto L16bf14;
        case 0x16bf54: goto L16bf54;
        case 0x16bf78: goto L16bf78;
        case 0x16bfa8: goto L16bfa8;
        case 0x16bfc4: goto L16bfc4;
        case 0x16bfd8: goto L16bfd8;
        case 0x16bfe8: goto L16bfe8;
        case 0x16c018: goto L16c018;
        case 0x16c034: goto L16c034;
        case 0x16c044: goto L16c044;
        case 0x16c058: goto L16c058;
        case 0x16c06c: goto L16c06c;
        case 0x16c080: goto L16c080;
        case 0x16c0d4: goto L16c0d4;
        case 0x16c104: goto L16c104;
        case 0x16c1b0: goto L16c1b0;
        case 0x16c1d4: goto L16c1d4;
        case 0x16c230: goto L16c230;
        case 0x16c2d0: goto L16c2d0;
        case 0x16c2f0: goto L16c2f0;
        case 0x16c308: goto L16c308;
        case 0x16c320: goto L16c320;
        case 0x16c32c: goto L16c32c;
        case 0x16c338: goto L16c338;
        case 0x16c398: goto L16c398;
        case 0x16c3c4: goto L16c3c4;
        case 0x16c4c0: goto L16c4c0;
        case 0x16c4ec: goto L16c4ec;
        case 0x16c560: goto L16c560;
        case 0x16c758: goto L16c758;
        case 0x16c83c: goto L16c83c;
        case 0x16c9b8: goto L16c9b8;
        case 0x16cc68: goto L16cc68;
        case 0x16ccb4: goto L16ccb4;
        case 0x16cb5c: goto L16cb5c;
        case 0x16cd44: goto L16cd44;
        case 0x16cfd0: goto L16cfd0;
        case 0x16c3a8: goto L16c3a8;
        case 0x16c3b4: goto L16c3b4;
        case 0x16c3dc: goto L16c3dc;
        case 0x16c3e8: goto L16c3e8;
        case 0x16c3f4: goto L16c3f4;
        case 0x16c404: goto L16c404;
        case 0x16c428: goto L16c428;
        case 0x16c474: goto L16c474;
        case 0x16c524: goto L16c524;
        case 0x16c568: goto L16c568;
        case 0x16c574: goto L16c574;
        case 0x16c640: goto L16c640;
        case 0x16c668: goto L16c668;
        case 0x16c684: goto L16c684;
        case 0x16c6c4: goto L16c6c4;
        case 0x16c6e4: goto L16c6e4;
        case 0x16c774: goto L16c774;
        case 0x16c77c: goto L16c77c;
        case 0x16c7c0: goto L16c7c0;
        case 0x16c844: goto L16c844;
        case 0x16c850: goto L16c850;
        case 0x16c898: goto L16c898;
        case 0x16c8dc: goto L16c8dc;
        case 0x16c8e4: goto L16c8e4;
        case 0x16c90c: goto L16c90c;
        case 0x16c914: goto L16c914;
        case 0x16c91c: goto L16c91c;
        case 0x16c960: goto L16c960;
        case 0x16c968: goto L16c968;
        case 0x16c988: goto L16c988;
        case 0x16c9a0: goto L16c9a0;
        case 0x16c9ac: goto L16c9ac;
        case 0x16c9c0: goto L16c9c0;
        case 0x16c9cc: goto L16c9cc;
        case 0x16c9d8: goto L16c9d8;
        case 0x16c9f8: goto L16c9f8;
        case 0x16ca20: goto L16ca20;
        case 0x16ca28: goto L16ca28;
        case 0x16ca44: goto L16ca44;
        case 0x16ca6c: goto L16ca6c;
        case 0x16ca98: goto L16ca98;
        case 0x16caa4: goto L16caa4;
        case 0x16cab0: goto L16cab0;
        case 0x16cac4: goto L16cac4;
        case 0x16cad8: goto L16cad8;
        case 0x16cae4: goto L16cae4;
        case 0x16cb44: goto L16cb44;
        case 0x16cb50: goto L16cb50;
        case 0x16cb64: goto L16cb64;
        case 0x16cb7c: goto L16cb7c;
        case 0x16cb90: goto L16cb90;
        case 0x16cba8: goto L16cba8;
        case 0x16cc10: goto L16cc10;
        case 0x16cc24: goto L16cc24;
        case 0x16cc2c: goto L16cc2c;
        case 0x16cc5c: goto L16cc5c;
        case 0x16cc98: goto L16cc98;
        case 0x16ccac: goto L16ccac;
        case 0x16cce8: goto L16cce8;
        case 0x16ccf0: goto L16ccf0;
        case 0x16cd50: goto L16cd50;
        case 0x16cd60: goto L16cd60;
        case 0x16cd74: goto L16cd74;
        case 0x16cd88: goto L16cd88;
        case 0x16cda0: goto L16cda0;
        case 0x16cde4: goto L16cde4;
        case 0x16ce28: goto L16ce28;
        case 0x16ce84: goto L16ce84;
        case 0x16ce94: goto L16ce94;
        case 0x16ceac: goto L16ceac;
        case 0x16cec4: goto L16cec4;
        case 0x16cf1c: goto L16cf1c;
        case 0x16cf3c: goto L16cf3c;
        case 0x16cf54: goto L16cf54;
        case 0x16cf90: goto L16cf90;
        case 0x16cfdc: goto L16cfdc;
        case 0x16cfec: goto L16cfec;
        case 0x16d000: goto L16d000;
        case 0x16d014: goto L16d014;
        case 0x16d02c: goto L16d02c;
        case 0x16d044: goto L16d044;
        case 0x16d058: goto L16d058;
        case 0x16d084: goto L16d084;
        case 0x16d090: goto L16d090;
        case 0x16d098: goto L16d098;
        case 0x16d0bc: goto L16d0bc;
        case 0x16d0d0: goto L16d0d0;
        case 0x16d0e8: goto L16d0e8;
        case 0x16d100: goto L16d100;
        case 0x16d12c: goto L16d12c;
        case 0x16d14c: goto L16d14c;
        case 0x16d170: goto L16d170;
        case 0x16d1b4: goto L16d1b4;
        case 0x16d1e8: goto L16d1e8;
        case 0x16d204: goto L16d204;
        case 0x16d218: goto L16d218;
        case 0x16d234: goto L16d234;
        case 0x16d248: goto L16d248;
        case 0x16d264: goto L16d264;
        case 0x16d278: goto L16d278;
        case 0x16d29c: goto L16d29c;
        case 0x16d2bc: goto L16d2bc;
        case 0x16d2cc: goto L16d2cc;
        case 0x16d2d4: goto L16d2d4;
        case 0x16d2ec: goto L16d2ec;
        case 0x16d300: goto L16d300;
        case 0x16d30c: goto L16d30c;
        case 0x16d31c: goto L16d31c;
        case 0x16d324: goto L16d324;
        case 0x16d330: goto L16d330;
        case 0x16d338: goto L16d338;
        case 0x16d3c4: goto L16d3c4;
        case 0x16d3cc: goto L16d3cc;
        case 0x16d3e8: goto L16d3e8;
        case 0x16d400: goto L16d400;
        case 0x16d418: goto L16d418;
        case 0x16d430: goto L16d430;
        case 0x16d49c: goto L16d49c;
        case 0x16d4b8: goto L16d4b8;
        case 0x16d4d0: goto L16d4d0;
        case 0x16d4e8: goto L16d4e8;
        case 0x16d4f0: goto L16d4f0;
        case 0x16d504: goto L16d504;
        case 0x16d514: goto L16d514;
        case 0x16d564: goto L16d564;
        case 0x16d5b0: goto L16d5b0;
        case 0x16d5f4: goto L16d5f4;
        case 0x16d62c: goto L16d62c;
        case 0x16d640: goto L16d640;
        default: break;
        }
        call.open(0x7e0, saves);
        DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x28) = f[26];
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x24) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x20) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0x1c) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).event = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).systemEvent = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        f[20] = edMoveCharaInfo(call.ram).scale;
        r[1].ud[0] = 0x1d20000;
        r[17].ud[0] = sx(edMoveCharaInfo(call.ram).camera);
        r[1].ud[0] = 0x1d20000;
        r[22].ud[0] = sx(edMoveCharaInfo(call.ram).viewCamera);
        r[1].ud[0] = 0x1d20000;
        DC_MEMBER(EdMoveCharaFrame, eventLock, call.ram, call.sp() + 0xd0) = edMoveCharaInfo(call.ram).eventLock;
        r[1].ud[0] = 0x1d20000;
        r[18].ud[0] = sx(edMoveCharaInfo(call.ram).chara);
        r[1].ud[0] = 0x1d20000;
        r[19].ud[0] = sx(edMoveCharaInfo(call.ram).inside);
        r[1].ud[0] = 0x1d20000;
        r[23].ud[0] = sx(edMoveCharaInfo(call.ram).ground);
        r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, eventLock, call.ram, call.sp() + 0xd0));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.edKeyLock) | 0x1;
            w.edKeyLock = r[2].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(w.edKeyLock);
            r[2].ud[0] = r[3].ud[0] & sx(0xfffffffe);
            w.edKeyLock = r[2].uw[0];
        }
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x140);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x16a240))
            return;
    L16a240:
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x16a258))
            return;
    L16a258:
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266ea0;
        r[3].ud[0] = sx(call.sp() + 0x160);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4] = r[17];
        if (call.callGuest(8, 0x1246d0, 0x16a278))
            return;
    L16a278:
        f[26] = f[0];
        if (call.callGuest(8, 0x169a70, 0x16a284)) // GetLXf
            return;
    L16a284:
        f[24] = f[0];
        if (call.callGuest(8, 0x169ab0, 0x16a290)) // GetLYf
            return;
    L16a290:
        f[23] = f[0];
        r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, eventLock, call.ram, call.sp() + 0xd0));
        if (r[2].ud[0] != 0)
            goto L16a2b0;
        r[2].ud[0] = sx(w.edFishState);
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L16a2b0:
            f[23] = 0;
            f[24] = f[23];
        }
        r[4].ud[0] = 0x80;
        if (call.callGuest(8, 0x169af0, 0x16a2c8)) // PadOn
            return;
    L16a2c8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().edDebugMove);
            if (sd(r[2].ud[0]) > 0)
            {
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[24] = bozo::fmul(call.ctx, f[24], f[0]);
                    f[23] = bozo::fmul(call.ctx, f[23], f[0]);
                    goto L16a314;
                }
                r[2].ud[0] = 0x3fc00000;
                f[0] = r[2].uw[0];
                f[24] = bozo::fmul(call.ctx, f[24], f[0]);
                f[23] = bozo::fmul(call.ctx, f[23], f[0]);
            }
        }
    L16a314:
        r[16] = {};
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[25] = r[2].uw[0];
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] == 0)
        {
            f[12] = f[26];
            if (call.callGuest(8, 0x11d6b0, 0x16a338)) // cosf
                return;
        L16a338:
            f[21] = bozo::fmul(call.ctx, f[24], f[0]);
            f[12] = f[26];
            if (call.callGuest(8, 0x11d8a0, 0x16a348)) // sinf
                return;
        L16a348:
            f[0] = bozo::fmul(call.ctx, f[23], f[0]);
            f[22] = bozo::fadd(call.ctx, f[21], f[0]);
            f[12] = f[26];
            if (call.callGuest(8, 0x11d6b0, 0x16a35c)) // cosf
                return;
        L16a35c:
            f[21] = bozo::fmul(call.ctx, f[23], f[0]);
            f[12] = f[26];
            if (call.callGuest(8, 0x11d8a0, 0x16a36c)) // sinf
                return;
        L16a36c:
            f[0] = bozo::fmul(call.ctx, f[24], f[0]);
            f[21] = bozo::fsub(call.ctx, f[21], f[0]);
            if (r[19].ud[0] != 0)
            {
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = f[22];
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168) = f[21];
            }
            else
            {
                f[1] = gpWord(call, -0x7e04);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = bozo::fmul(call.ctx, f[1], f[22]);
                f[0] = bozo::fmul(call.ctx, f[1], f[21]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168) = f[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[18].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x180);
                r[5].ud[0] = sx(r[18].uw[0] + 0x1210);
                if (call.callGuest(8, 0x121648, 0x16a3bc))
                    return;
            L16a3bc:
                r[2].ud[0] = sx(call.sp() + 0x184);
                f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L16a3e8;
                }
                f[1] = f[1] ^ 0x80000000;
            L16a3e8:
                DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[1];
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160), f[1]);
                f[0] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168), f[1]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168) = f[0];
            }
            f[0] = 0;
            {
                const bool c = bozo::ps2f::eq(f[0], f[24]);
                call.leaveCondition(c);
                if (!c)
                    goto L16a42c;
            }
            {
                const bool c = bozo::ps2f::eq(f[0], f[23]);
                call.leaveCondition(c);
                if (c)
                    goto L16a4a0;
            }
        L16a42c:
            call.ctx->facc = bozo::fmul(call.ctx, f[24], f[24]);
            f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[23], f[23]);
            if (call.callGuest(8, 0x11de68, 0x16a43c)) // sqrtf
                return;
        L16a43c:
            f[1] = gpWord(call, -0x7e90);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L16a46c;
            }
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = 1;
            }
            else
            {
            L16a46c:
                r[16].ud[0] = 2;
                f[1] = bozo::fadd(call.ctx, gpWord(call, -0x7f64), f[0]);
                f[25] = bozo::fmul(call.ctx, gpWord(call, -0x7e00), f[1]);
                f[0] = gpWord(call, -0x7e90);
                {
                    const bool c = bozo::ps2f::le(f[25], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L16a4a4;
                }
                f[25] = f[0];
                goto L16a4a4;
            L16a4a0:
                r[16] = {};
            }
        L16a4a4:
            f[0] = 0;
            {
                const bool c = bozo::ps2f::eq(f[0], f[22]);
                call.leaveCondition(c);
                if (!c)
                    goto L16a4cc;
            }
            {
                const bool c = bozo::ps2f::eq(f[0], f[21]);
                call.leaveCondition(c);
                if (c)
                    goto L16a688;
            }
        L16a4cc:
            f[12] = f[22];
            f[13] = f[21];
            if (call.callGuest(8, 0x11dd40, 0x16a4dc)) // atan2f
                return;
        L16a4dc:
            f[12] = DC_MEMBER(EdMoveCharaFrame, rotation.y, call.ram, call.sp() + 0x154);
            f[13] = f[0];
            f[14] = gpWord(call, -0x7f64);
            r[4] = {};
            if (call.callGuest(8, 0x1239d0, 0x16a4f4)) // AngleInterpolate
                return;
        L16a4f4:
            f[12] = 0;
            f[14] = f[12];
            r[4] = r[18];
            f[13] = f[0];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x16a518))
                return;
        L16a518:
        }
        else
        {
            if (r[19].ud[0] != 0)
            {
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[0], f[24]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L16a54c;
                }
                if (call.callGuest(8, 0x1699f0, 0x16a548)) // GetRXf
                    return;
            L16a548:
                f[24] = f[0];
            L16a54c:
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x190);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x16a564))
                    return;
            L16a564:
                r[2].ud[0] = sx(call.sp() + 0x194);
                f[1] = bozo::fsub(call.ctx, DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]), bozo::fmul(call.ctx, gpWord(call, -0x7dfc), f[24]));
                DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]) = f[1];
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L16a5a0;
                }
                f[1] = DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7e68));
                DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]) = f[0];
            L16a5a0:
                f[1] = DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]);
                f[0] = gpWord(call, -0x7df8);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L16a5c4;
                }
                f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7df4));
                DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]) = f[0];
            L16a5c4:
                f[26] = DC_MEMBER(EdMoveCharaFrame, eyeTurn.y, call.ram, r[2].uw[0]);
                w.edEyeYaw = f[26];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x190);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x34));
                if (call.callGuest(8, r[25].uw[0], 0x16a5e4))
                    return;
            L16a5e4:
                f[12] = f[26];
                if (call.callGuest(8, 0x11d8a0, 0x16a5f0)) // sinf
                    return;
            L16a5f0:
                f[22] = bozo::fmul(call.ctx, f[23], f[0]);
                f[12] = f[26];
                if (call.callGuest(8, 0x11d6b0, 0x16a600)) // cosf
                    return;
            L16a600:
                f[21] = bozo::fmul(call.ctx, f[23], f[0]);
                f[1] = gpWord(call, -0x7f60);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = bozo::fmul(call.ctx, f[1], f[22] ^ 0x80000000);
                f[0] = bozo::fmul(call.ctx, f[1], f[21] ^ 0x80000000);
                r[20].ud[0] = sx(call.sp() + 0x168);
                DC_MEMBER(FVector, z, call.ram, r[20].uw[0]) = f[0];
                r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[18].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x1a0);
                    r[5].ud[0] = sx(r[18].uw[0] + 0x1210);
                    if (call.callGuest(8, 0x121648, 0x16a640))
                        return;
                L16a640:
                    r[2].ud[0] = sx(call.sp() + 0x1a4);
                    f[1] = DC_MEMBER(FVector, y, call.ram, r[2].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16a66c;
                    }
                    f[1] = f[1] ^ 0x80000000;
                L16a66c:
                    DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[1];
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160), f[1]);
                    f[0] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, r[20].uw[0]), f[1]);
                    DC_MEMBER(FVector, z, call.ram, r[20].uw[0]) = f[0];
                }
            }
        }
    L16a688:
        r[2].ud[0] = sx(w.edKeyLock) & 0x6;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.edFishState);
            r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = r[16].uw[0];
                DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = f[25];
            }
        }
        r[4].ud[0] = 0x20;
        if (call.callGuest(8, 0x169b30, 0x16a6c8)) // PadDown
            return;
    L16a6c8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().edDebugMove);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, eventLock, call.ram, call.sp() + 0xd0));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(w.edFishState);
                    r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x1b0);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getVelocityVec, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x48));
                        if (call.callGuest(8, r[25].uw[0], 0x16a710))
                            return;
                    L16a710:
                        r[2].ud[0] = 0x40000000;
                        DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1b4) = r[2].uw[0];
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x1b0);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x1c));
                        if (call.callGuest(8, r[25].uw[0], 0x16a730))
                            return;
                    }
                }
            }
        }
    L16a730:
        r[4] = r[18];
        if (call.callGuest(8, 0x1384e0, 0x16a73c)) // CCharacter::GetNowTime
            return;
    L16a73c:
        f[21] = f[0];
        r[2].ud[0] = sx(world().workBuffer);
        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(world().workBuffer);
        r[5].ud[0] = 0x7d0;
        if (call.callGuest(8, 0x1278a0, 0x16a758))
            return;
    L16a758:
        r[20] = r[2];
        r[21] = {};
        if (r[19].ud[0] == 0)
        {
            r[4] = r[23];
            r[5] = r[20];
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148);
            if (call.callGuest(8, 0x1a4ee0, 0x16a784)) // CEditGround::PickUpPoly
                return;
        L16a784:
            r[21] = r[2];
        }
        else
        {
            f[1] = 0x41a00000;
            f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
            DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x1d0) = bozo::fadd(call.ctx, f[1], f[2]);
            DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x1e0) = bozo::fsub(call.ctx, f[2], f[1]);
            f[2] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148);
            DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x1d8) = bozo::fadd(call.ctx, f[1], f[2]);
            DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x1e8) = bozo::fsub(call.ctx, f[2], f[1]);
            r[2].ud[0] = 0x447a0000;
            f[1] = r[2].uw[0];
            f[2] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144);
            DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x1d4) = bozo::fadd(call.ctx, f[1], f[2]);
            f[0] = bozo::fsub(call.ctx, f[2], f[1]);
            DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x1e4) = f[0];
            r[16] = {};
            goto L16a840;
            for (;;)
            {
            L16a7e8:
                r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                r[1].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(edMoveCharaInfo(call.ram).parts);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1574f0, 0x16a810))
                    return;
            L16a810:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(((r[21].uw[0] << 2) + r[21].uw[0]) << 4);
                    r[5].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                    r[4] = r[2];
                    r[6].ud[0] = sx(call.sp() + 0x1d0);
                    if (call.callGuest(8, 0x12a390, 0x16a838)) // C::PickUpNearPoly
                        return;
                L16a838:
                    r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L16a840:
                r[1].ud[0] = 0x1d20000;
                r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(edMoveCharaInfo(call.ram).partsNum)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x16a7e8))
                    return;
            }
        }
        r[2].ud[0] = sx(((r[21].uw[0] << 2) + r[21].uw[0]) << 4);
        r[7].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[1].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(edMoveCharaInfo(call.ram).eventPoints);
        r[1].ud[0] = 0x1d20000;
        r[6].ud[0] = sx(edMoveCharaInfo(call.ram).eventPointsNum);
        f[12] = f[20];
        if (call.callGuest(8, 0x184a50, 0x16a884))
            return;
    L16a884:
        r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(((r[21].uw[0] << 2) + r[21].uw[0]) << 4);
            r[4].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x1a92a0, 0x16a8b0)) // FishingPickUpPoly
                return;
        L16a8b0:
            r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        }
        r[16] = {};
        goto L16a948;
        for (;;)
        {
        L16a8c0:
            r[4] = {};
            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(0x1d26ffcu + r[3].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, on, call.ram, r[2].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d27000u + r[3].uw[0]);
                r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, homeReady, call.ram, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 0 + 0x1;
                }
            }
            r[2].ud[0] = r[4].ud[0] & 0xff;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = sx(0x1d25b90u + r[3].uw[0]);
                r[2].ud[0] = sx(((r[21].uw[0] << 2) + r[21].uw[0]) << 4);
                r[6].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1566d0, 0x16a940)) // CNPCharacter::PickUpPoly
                    return;
            L16a940:
                r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L16a948:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x16a8c0))
                return;
        }
        r[1].ud[0] = sd(r[21].ud[0]) < 201 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a1e0;
            r[5] = r[21];
            if (call.callGuest(8, 0x104698, 0x16a974))
                return;
        }
    L16a974:
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x1f0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getVelocityVec, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x48));
        if (call.callGuest(8, r[25].uw[0], 0x16a98c))
            return;
    L16a98c:
        r[16].ud[0] = sx(call.sp() + 0x1f4);
        f[0] = DC_MEMBER(EdMoveCharaFrame, velocity.y, call.ram, r[16].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x164);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[6].ud[0] = sx(call.sp() + 0x1c0);
        r[7].ud[0] = sx(r[18].uw[0] + 0x11d0);
        r[8] = r[20];
        r[9] = r[21];
        r[10] = {};
        if (call.callGuest(8, 0x14a680, 0x16a9c0))
            return;
    L16a9c0:
        r[2].ud[0] = sd(sx(world().edDebugMove)) < 2 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1c0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160));
            f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148);
            f[0] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168));
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1c8) = f[0];
        }
        r[2].ud[0] = sx(0xffffffff);
        DC_MEMBER(EdMoveCharaFrame, eventNo, call.ram, call.sp() + 0x7d0) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x270);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x121830, 0x16aa08))
            return;
    L16aa08:
        r[2].ud[0] = 0x3f000000;
        f[1] = bozo::fmul(call.ctx, r[2].uw[0], DC_FIELD(CMainChara, chara.shopTalkScale, call.ram, r[18].uw[0]));
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x274), f[1]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x274) = f[0];
        r[30].ud[0] = sx(call.sp() + 0x154);
        f[12] = DC_MEMBER(EdMoveCharaFrame, rotation.y, call.ram, r[30].uw[0]);
        if (call.callGuest(8, 0x11d8a0, 0x16aa34)) // sinf
            return;
    L16aa34:
        r[2].ud[0] = 0x40f00000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x250) = f[0];
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x254) = 0;
        f[12] = DC_MEMBER(EdMoveCharaFrame, rotation.y, call.ram, r[30].uw[0]);
        if (call.callGuest(8, 0x11d6b0, 0x16aa58)) // cosf
            return;
    L16aa58:
        r[2].ud[0] = 0x40f00000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x258) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x270);
        r[5].ud[0] = sx(call.sp() + 0x250);
        r[6].ud[0] = sx(call.sp() + 0x200);
        r[7].ud[0] = sx(call.sp() + 0x7d0);
        r[8].ud[0] = sx(call.sp() + 0x260);
        r[9] = r[20];
        r[10] = r[21];
        r[11] = {};
        if (call.callGuest(8, 0x14ad90, 0x16aa94)) // GetEventPoly
            return;
    L16aa94:
        DC_MEMBER(EdMoveCharaFrame, eventPoly, call.ram, call.sp() + 0xec) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[6].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x1217b8, 0x16aaac))
            return;
    L16aaac:
        r[3].ud[0] = sx(call.sp() + 0x1c4);
        f[1] = DC_MEMBER(FVector, y, call.ram, r[3].uw[0]);
        r[2].ud[0] = 0xffffffffc47a0000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L16aad8;
        }
        r[2].ud[0] = 0x447a0000;
        DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = r[2].uw[0];
    L16aad8:
        if (r[19].ud[0] != 0)
        {
            f[1] = DC_MEMBER(FVector, y, call.ram, r[3].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L16ab08;
            }
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = 0;
            r[2].ud[0] = 1;
            DC_FIELD(CMainChara, word11D0, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
    L16ab08:
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x16ab20))
            return;
    L16ab20:
        f[1] = bozo::fadd(call.ctx, DC_MEMBER(EdMoveCharaFrame, velocity.y, call.ram, r[16].uw[0]), gpWord(call, -0x7de0));
        DC_MEMBER(EdMoveCharaFrame, velocity.y, call.ram, r[16].uw[0]) = f[1];
        r[2].ud[0] = 0xffffffffc0800000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L16ab50;
        }
        DC_MEMBER(EdMoveCharaFrame, velocity.y, call.ram, r[16].uw[0]) = r[2].uw[0];
    L16ab50:
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x1f0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x1c));
        if (call.callGuest(8, r[25].uw[0], 0x16ab68))
            return;
    L16ab68:
        r[2].ud[0] = sx(w.edKeyLock) & 0x2;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
            r[2].ud[0] = 3;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(w.edViewMode);
                if (r[2].ud[0] == 0)
                    goto L16aba4;
            }
            r[3].ud[0] = sx(w.edKeyLock);
            r[2].ud[0] = r[3].ud[0] & sx(0xfffffffd);
            w.edKeyLock = r[2].uw[0];
        }
    L16aba4:
        r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            f[1] = DC_MEMBER(EdMoveCharaFrame, velocity.y, call.ram, r[16].uw[0]);
            r[3].ud[0] = 0xffffffffbf800000ull;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L16abf0;
            }
            r[2].ud[0] = sx(w.edKeyLock) | 0x2;
            w.edKeyLock = r[2].uw[0];
            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 9;
            r[2].ud[0] = 6;
            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = r[2].uw[0];
            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[3].uw[0];
        L16abf0:
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x7c0) = 0;
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x7c4) = 0;
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x7c8) = 0;
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x7c0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x1c));
            if (call.callGuest(8, r[25].uw[0], 0x16ac14))
                return;
        L16ac14:
            r[3].ud[0] = sx(w.edKeyLock);
            r[2].ud[0] = r[3].ud[0] & sx(0xfffffffb);
            w.edKeyLock = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(w.edKeyLock) | 0x4;
            w.edKeyLock = r[2].uw[0];
            f[1] = DC_MEMBER(EdMoveCharaFrame, velocity.y, call.ram, r[16].uw[0]);
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L16ac6c;
            }
            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 8;
            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
    L16ac6c:
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] == 0)
        {
            if (r[19].ud[0] == 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x124b00, 0x16ac8c)) // CCamera::FollowOn
                    return;
            L16ac8c:
                r[4].ud[0] = sx(call.sp() + 0x280);
                r[5].ud[0] = sx(call.sp() + 0x1c0);
                if (call.callGuest(8, 0x121830, 0x16ac9c))
                    return;
            L16ac9c:
                f[2] = 0x40e00000;
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x280), bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x170)));
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x280) = f[0];
                r[1].ud[0] = 0x260000;
                f[1] = bozo::fadd(call.ctx, bozo::fmul(call.ctx, 0x40000000u, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x174)), edMoveReference(call.ram).y);
                r[3].ud[0] = sx(call.sp() + 0x284);
                DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[3].uw[0]), bozo::fadd(call.ctx, 0x41600000u, f[1]));
                r[2].ud[0] = sx(call.sp() + 0x288);
                f[1] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x178)));
                DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = f[0];
                r[4] = r[17];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x280);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[3].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x124ae0, 0x16ad24))
                    return;
            L16ad24:
                goto L16ad40;
            }
        }
        r[4] = r[22];
        r[5] = r[18];
        r[6] = r[19];
        if (call.callGuest(8, 0x169dd0, 0x16ad40))
            return;
    L16ad40:
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x169b30, 0x16ad5c)) // PadDown
                return;
        L16ad5c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.edViewMode);
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x290);
                    if (call.callGuest(8, 0x124670, 0x16ad80))
                        return;
                L16ad80:
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x2a0);
                    if (call.callGuest(8, 0x1246a0, 0x16ad90))
                        return;
                L16ad90:
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x290);
                    if (call.callGuest(8, 0x124290, 0x16ada0))
                        return;
                L16ada0:
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x2a0);
                    if (call.callGuest(8, 0x124310, 0x16adb0)) // CCamera::SetRef
                        return;
                L16adb0:
                    r[2].ud[0] = 0 < sx(w.edViewMode) ? 1 : 0;
                    r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
                    w.edViewMode = r[2].uw[0];
                    r[4] = r[18];
                    if (call.callGuest(8, 0x169d90, 0x16add0))
                        return;
                L16add0:
                    goto L16ade8;
                }
                r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
                w.edViewMode = r[2].uw[0];
            }
        }
    L16ade8:
        DC_MEMBER(EdMoveCharaFrame, onDoor, call.ram, call.sp() + 0xf0) = 0;
        r[2].ud[0] = sx(DC_FIELD(CMainChara, word1230, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, half1284, call.ram, r[18].uw[0])));
            r[2].ud[0] = 0xa;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 1;
                DC_MEMBER(EdMoveCharaFrame, onDoor, call.ram, call.sp() + 0xf0) = r[2].uw[0];
            }
        }
        DC_MEMBER(EdMoveCharaFrame, canMove, call.ram, call.sp() + 0x100) = 1;
        r[22].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, canMove, call.ram, call.sp() + 0x100));
        r[20] = r[22];
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] == 0)
        {
            if (r[19].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().edDebugMove);
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0xf0000;
                    r[2].ud[0] = r[2].ud[0] | 0x4240;
                    f[0] = r[2].uw[0];
                    f[22] = bozo::ps2f::fromInt(f[0]);
                    f[25] = f[22];
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x2c0);
                    if (call.callGuest(8, 0x124670, 0x16ae6c))
                        return;
                L16ae6c:
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x2e0);
                    if (call.callGuest(8, 0x1246a0, 0x16ae7c))
                        return;
                L16ae7c:
                    r[4].ud[0] = sx(call.sp() + 0x300);
                    r[5].ud[0] = sx(call.sp() + 0x2e0);
                    r[6].ud[0] = sx(call.sp() + 0x2c0);
                    if (call.callGuest(8, 0x1217b8, 0x16ae90))
                        return;
                L16ae90:
                    r[4].ud[0] = sx(call.sp() + 0x2f0);
                    r[5].ud[0] = sx(call.sp() + 0x2c0);
                    r[6].ud[0] = sx(call.sp() + 0x300);
                    if (call.callGuest(8, 0x1217b8, 0x16aea4))
                        return;
                L16aea4:
                    r[4].ud[0] = sx(call.sp() + 0x370);
                    r[5].ud[0] = sx(call.sp() + 0x300);
                    if (call.callGuest(8, 0x121648, 0x16aeb4))
                        return;
                L16aeb4:
                    r[2].ud[0] = sx(world().workBuffer);
                    DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                    r[4].ud[0] = sx(world().workBuffer);
                    r[5].ud[0] = 0x7d0;
                    if (call.callGuest(8, 0x1278a0, 0x16aecc))
                        return;
                L16aecc:
                    r[21] = r[2];
                    r[4].ud[0] = sx(call.sp() + 0x2f0);
                    r[5].ud[0] = sx(call.sp() + 0x2e0);
                    if (call.callGuest(8, 0x123590, 0x16aee0))
                        return;
                L16aee0:
                    f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2c0);
                    DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x390) = bozo::fadd(call.ctx, f[2], f[0]);
                    DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x3a0) = bozo::fsub(call.ctx, f[2], f[0]);
                    f[2] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2c8);
                    DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x398) = bozo::fadd(call.ctx, f[2], f[0]);
                    DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x3a8) = bozo::fsub(call.ctx, f[2], f[0]);
                    f[2] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2c4);
                    f[1] = 0x42c80000;
                    DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x394) = bozo::fadd(call.ctx, f[1], f[2]);
                    f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                    DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x3a4) = f[0];
                    r[1].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[23];
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x390);
                        r[7].ud[0] = 1;
                        if (call.callGuest(8, 0x1a5210, 0x16af58)) // CEditGround::PickUpCameraPoly
                            return;
                    L16af58:
                    }
                    else
                    {
                        r[4] = r[23];
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x390);
                        r[7].ud[0] = 0xffff;
                        if (call.callGuest(8, 0x1a5210, 0x16af78)) // CEditGround::PickUpCameraPoly
                            return;
                    }
                L16af78:
                    r[30] = r[2];
                    r[2].ud[0] = 0x41200000;
                    f[12] = r[2].uw[0];
                    r[4] = r[21];
                    r[5] = r[30];
                    r[6].ud[0] = sx(call.sp() + 0x2c0);
                    r[7].ud[0] = sx(call.sp() + 0x380);
                    r[8] = {};
                    if (call.callGuest(8, 0x14b830, 0x16afa0)) // CheckCameraWidth
                        return;
                L16afa0:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0x3b0);
                        r[5].ud[0] = sx(call.sp() + 0x2e0);
                        r[6].ud[0] = sx(call.sp() + 0x2c0);
                        if (call.callGuest(8, 0x1217b8, 0x16afbc))
                            return;
                    L16afbc:
                        r[4].ud[0] = sx(call.sp() + 0x3c0);
                        r[5].ud[0] = sx(call.sp() + 0x2e0);
                        r[6].ud[0] = sx(call.sp() + 0x380);
                        if (call.callGuest(8, 0x1217b8, 0x16afd0))
                            return;
                    L16afd0:
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x3c4) = 0;
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x3b4) = 0;
                        r[4].ud[0] = sx(call.sp() + 0x3b0);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x16afe8))
                            return;
                    L16afe8:
                        r[4].ud[0] = sx(call.sp() + 0x3c0);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x16aff8))
                            return;
                    L16aff8:
                        r[4].ud[0] = sx(call.sp() + 0x3d0);
                        r[5].ud[0] = sx(call.sp() + 0x3b0);
                        r[6].ud[0] = sx(call.sp() + 0x3c0);
                        if (call.callGuest(8, 0x121600, 0x16b00c))
                            return;
                    L16b00c:
                        r[2].ud[0] = 0x3f000000;
                        f[1] = r[2].uw[0];
                        r[16].ud[0] = sx(call.sp() + 0x3d4);
                        f[0] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x124b50, 0x16b02c))
                            return;
                    L16b02c:
                        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x3c0) ^ 0x80000000;
                        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x3c8);
                        f[13] = f[0] ^ 0x80000000;
                        if (call.callGuest(8, 0x11dd40, 0x16b044)) // atan2f
                            return;
                    L16b044:
                        r[4] = r[17];
                        f[12] = f[0];
                        if (call.callGuest(8, 0x124b30, 0x16b054)) // CCamera::SetAngleSoon
                            return;
                    L16b054:
                        f[1] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L16b074;
                        }
                        r[22] = {};
                    L16b074:
                        r[2].ud[0] = 0xffffffff80000000ull;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16b094;
                        }
                        r[20] = {};
                    }
                L16b094:
                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                    r[4] = r[21];
                    r[5] = r[30];
                    r[6].ud[0] = sx(call.sp() + 0x2e0);
                    r[7].ud[0] = sx(call.sp() + 0x2f0);
                    r[8].ud[0] = 0x20;
                    r[9].ud[0] = sx(call.sp() + 0x3e0);
                    r[10].ud[0] = sx(call.sp() + 0x460);
                    r[11].ud[0] = 1;
                    if (call.callGuest(8, 0x14a230, 0x16b0c0)) // CheckHits
                        return;
                L16b0c0:
                    DC_MEMBER(EdMoveCharaFrame, hitCount, call.ram, call.sp() + 0x11c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x660);
                    r[5].ud[0] = sx(call.sp() + 0x2c0);
                    if (call.callGuest(8, 0x121830, 0x16b0d4))
                        return;
                L16b0d4:
                    r[23].ud[0] = sx(call.sp() + 0x308);
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x340) = DC_MEMBER(FVector, z, call.ram, r[23].uw[0]);
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x344) = 0;
                    f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x300) ^ 0x80000000;
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x348) = f[0];
                    r[4].ud[0] = sx(call.sp() + 0x340);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x16b100))
                        return;
                L16b100:
                    r[2].ud[0] = 0x42c80000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x360);
                    r[5].ud[0] = sx(call.sp() + 0x340);
                    if (call.callGuest(8, 0x1217e8, 0x16b118))
                        return;
                L16b118:
                    r[4].ud[0] = sx(call.sp() + 0x320);
                    r[5].ud[0] = sx(call.sp() + 0x660);
                    r[6].ud[0] = sx(call.sp() + 0x360);
                    if (call.callGuest(8, 0x1217a0, 0x16b12c))
                        return;
                L16b12c:
                    r[4] = r[21];
                    r[5] = r[30];
                    r[6].ud[0] = sx(call.sp() + 0x660);
                    r[7].ud[0] = sx(call.sp() + 0x320);
                    r[8].ud[0] = sx(call.sp() + 0x2d0);
                    r[9].ud[0] = 1;
                    r[10] = {};
                    if (call.callGuest(8, 0x149d50, 0x16b150)) // CheckHit
                        return;
                L16b150:
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
                        r[16].ud[0] = sx(r[2].uw[0] + 0x30);
                        r[4] = r[16];
                        r[5] = r[16];
                        if (call.callGuest(8, 0x121648, 0x16b17c))
                            return;
                    L16b17c:
                        r[4].ud[0] = sx(call.sp() + 0x340);
                        r[5] = r[16];
                        if (call.callGuest(8, 0x121620, 0x16b18c))
                            return;
                    L16b18c:
                        f[1] = gpWord(call, -0x7f5c);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L16b1bc;
                        }
                        r[4].ud[0] = sx(call.sp() + 0x660);
                        r[5].ud[0] = sx(call.sp() + 0x2d0);
                        if (call.callGuest(8, 0x123590, 0x16b1b0))
                            return;
                    L16b1b0:
                        f[22] = f[0];
                        goto L16b1ec;
                    L16b1bc:
                        r[4].ud[0] = sx(call.sp() + 0x660);
                        r[5].ud[0] = sx(call.sp() + 0x2d0);
                        if (call.callGuest(8, 0x123590, 0x16b1cc))
                            return;
                    L16b1cc:
                        r[2].ud[0] = 0x40a00000;
                        f[1] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16b1ec;
                        }
                        r[22] = {};
                    }
                L16b1ec:
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x350) = DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) ^ 0x80000000;
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x354) = 0;
                    f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x300);
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x358) = f[0];
                    r[4].ud[0] = sx(call.sp() + 0x350);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x16b214))
                        return;
                L16b214:
                    r[2].ud[0] = 0x42c80000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x360);
                    r[5].ud[0] = sx(call.sp() + 0x350);
                    if (call.callGuest(8, 0x1217e8, 0x16b22c))
                        return;
                L16b22c:
                    r[4].ud[0] = sx(call.sp() + 0x330);
                    r[5].ud[0] = sx(call.sp() + 0x660);
                    r[6].ud[0] = sx(call.sp() + 0x360);
                    if (call.callGuest(8, 0x1217a0, 0x16b240))
                        return;
                L16b240:
                    r[4] = r[21];
                    r[5] = r[30];
                    r[6].ud[0] = sx(call.sp() + 0x660);
                    r[7].ud[0] = sx(call.sp() + 0x330);
                    r[8].ud[0] = sx(call.sp() + 0x2d0);
                    r[9].ud[0] = 1;
                    r[10] = {};
                    if (call.callGuest(8, 0x149d50, 0x16b264)) // CheckHit
                        return;
                L16b264:
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
                        r[16].ud[0] = sx(r[2].uw[0] + 0x30);
                        r[4] = r[16];
                        r[5] = r[16];
                        if (call.callGuest(8, 0x121648, 0x16b290))
                            return;
                    L16b290:
                        r[4].ud[0] = sx(call.sp() + 0x350);
                        r[5] = r[16];
                        if (call.callGuest(8, 0x121620, 0x16b2a0))
                            return;
                    L16b2a0:
                        f[1] = gpWord(call, -0x7f5c);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L16b2d0;
                        }
                        r[4].ud[0] = sx(call.sp() + 0x660);
                        r[5].ud[0] = sx(call.sp() + 0x2d0);
                        if (call.callGuest(8, 0x123590, 0x16b2c4))
                            return;
                    L16b2c4:
                        f[25] = f[0];
                        goto L16b300;
                    L16b2d0:
                        r[4].ud[0] = sx(call.sp() + 0x660);
                        r[5].ud[0] = sx(call.sp() + 0x2d0);
                        if (call.callGuest(8, 0x123590, 0x16b2e0))
                            return;
                    L16b2e0:
                        r[2].ud[0] = 0x40a00000;
                        f[1] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16b300;
                        }
                        r[20] = {};
                    }
                L16b300:
                    r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitCount, call.ram, call.sp() + 0x11c));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = 0x42a00000;
                        w.edMoveRange = r[2].uw[0];
                        r[23].ud[0] = sx(0xffffffff);
                        r[16] = {};
                        goto L16b370;
                        for (;;)
                        {
                        L16b324:
                            r[2].ud[0] = sx((r[16].uw[0] << 4) + call.sp());
                            r[4].ud[0] = sx(call.sp() + 0x310);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x460);
                            r[6].ud[0] = sx(call.sp() + 0x2c0);
                            if (call.callGuest(8, 0x1217b8, 0x16b340))
                                return;
                        L16b340:
                            r[4].ud[0] = sx(call.sp() + 0x300);
                            r[5].ud[0] = sx(call.sp() + 0x310);
                            if (call.callGuest(8, 0x121620, 0x16b350))
                                return;
                        L16b350:
                            f[1] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L16b380;
                            }
                            r[23] = r[16];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        L16b370:
                            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(EdMoveCharaFrame, hitCount, call.ram, call.sp() + 0x11c))) ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x16b324))
                                return;
                        }
                    L16b380:
                        if (sd(r[23].ud[0]) >= 0)
                        {
                            DC_MEMBER(EdMoveCharaFrame, canMove, call.ram, call.sp() + 0x100) = 0;
                            DC_MEMBER(EdMoveCharaFrame, hitOffset, call.ram, call.sp() + 0x130) = r[23].uw[0] << 2;
                            r[16].ud[0] = sx((DC_MEMBER(EdMoveCharaFrame, hitOffset, call.ram, call.sp() + 0x130) + call.sp()) + 0x3e0);
                            r[3].ud[0] = sx(word(call, r[16].uw[0]));
                            r[2].ud[0] = sx(r[21].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 4));
                            r[4].ud[0] = sx(call.sp() + 0x670);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                            if (call.callGuest(8, 0x121830, 0x16b3c4))
                                return;
                        L16b3c4:
                            r[4].ud[0] = sx(call.sp() + 0x370);
                            r[5].ud[0] = sx(call.sp() + 0x670);
                            if (call.callGuest(8, 0x121620, 0x16b3d4))
                                return;
                        L16b3d4:
                            f[1] = 0;
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L16b598;
                            }
                            r[3].ud[0] = sx(r[23].uw[0] + 0x1);
                            r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitCount, call.ram, call.sp() + 0x11c));
                            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(((r[3].uw[0] << 4) + call.sp()) + 0x460);
                                DC_MEMBER(EdMoveCharaFrame, hitPoint, call.ram, call.sp() + 0x120) = r[2].uw[0];
                                r[4].ud[0] = sx(call.sp() + 0x2c0);
                                r[5].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitPoint, call.ram, call.sp() + 0x120));
                                if (call.callGuest(8, 0x123590, 0x16b420))
                                    return;
                            L16b420:
                                f[26] = f[0];
                                r[2].ud[0] = sx((r[23].uw[0] << 4) + call.sp());
                                r[23].ud[0] = sx(r[2].uw[0] + 0x460);
                                r[4].ud[0] = sx(call.sp() + 0x2c0);
                                r[5] = r[23];
                                if (call.callGuest(8, 0x123590, 0x16b440))
                                    return;
                            L16b440:
                                f[1] = bozo::fsub(call.ctx, f[26], f[0]);
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L16b498;
                                }
                                r[3].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitPolys[1], call.ram, (DC_MEMBER(EdMoveCharaFrame, hitOffset, call.ram, call.sp() + 0x130) + call.sp()) + 0x3e4));
                                r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 4);
                                r[5].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[4] = r[17];
                                r[6].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitPoint, call.ram, call.sp() + 0x120));
                                f[12] = f[22];
                                f[13] = f[25];
                                if (call.callGuest(8, 0x169b70, 0x16b490)) // CameraAutoMove
                                    return;
                            L16b490:
                                goto L16b598;
                            L16b498:
                                r[3].ud[0] = sx(word(call, r[16].uw[0]));
                                r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 4);
                                r[5].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[4] = r[17];
                                r[6] = r[23];
                                f[12] = f[22];
                                f[13] = f[25];
                                if (call.callGuest(8, 0x169b70, 0x16b4c4)) // CameraAutoMove
                                    return;
                            L16b4c4:
                                goto L16b598;
                            }
                            r[3].ud[0] = sx(word(call, r[16].uw[0]));
                            r[5].ud[0] = sx(r[21].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 4));
                            r[2].ud[0] = sx((r[23].uw[0] << 4) + call.sp());
                            r[16].ud[0] = sx(r[2].uw[0] + 0x460);
                            r[4] = r[17];
                            r[6] = r[16];
                            f[12] = f[22];
                            f[13] = f[25];
                            if (call.callGuest(8, 0x169b70, 0x16b504)) // CameraAutoMove
                                return;
                        L16b504:
                            r[4].ud[0] = sx(call.sp() + 0x2b0);
                            r[5] = r[16];
                            if (call.callGuest(8, 0x121830, 0x16b514))
                                return;
                        L16b514:
                            goto L16b598;
                        }
                        r[3].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitPolys[0], call.ram, call.sp() + 0x3e0));
                        r[2].ud[0] = sx(r[21].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 4));
                        r[4].ud[0] = sx(call.sp() + 0x680);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                        if (call.callGuest(8, 0x121830, 0x16b540))
                            return;
                    L16b540:
                        r[4].ud[0] = sx(call.sp() + 0x300);
                        r[5].ud[0] = sx(call.sp() + 0x680);
                        if (call.callGuest(8, 0x121620, 0x16b550))
                            return;
                    L16b550:
                        f[1] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16b598;
                        }
                        r[3].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitPolys[0], call.ram, call.sp() + 0x3e0));
                        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 4);
                        r[5].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[4] = r[17];
                        r[6].ud[0] = sx(call.sp() + 0x460);
                        f[12] = f[22];
                        f[13] = f[25];
                        if (call.callGuest(8, 0x169b70, 0x16b594)) // CameraAutoMove
                            return;
                    L16b594:
                        DC_MEMBER(EdMoveCharaFrame, canMove, call.ram, call.sp() + 0x100) = 0;
                    }
                L16b598:
                    r[4].ud[0] = sx(call.sp() + 0x2f0);
                    r[5].ud[0] = sx(call.sp() + 0x2c0);
                    if (call.callGuest(8, 0x121830, 0x16b5a8))
                        return;
                L16b5a8:
                    f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2f4);
                    f[0] = bozo::fadd(call.ctx, f[1], 0x41700000u);
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2f4) = f[0];
                    r[2].ud[0] = 0xffffffffc2c80000ull;
                    f[12] = r[2].uw[0];
                    r[4] = r[21];
                    r[5] = r[30];
                    r[6].ud[0] = sx(call.sp() + 0x2f0);
                    r[7].ud[0] = sx(call.sp() + 0x2d0);
                    r[8] = {};
                    if (call.callGuest(8, 0x14a080, 0x16b5e4)) // CheckHitVertical
                        return;
                L16b5e4:
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[21].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
                        r[4].ud[0] = sx(call.sp() + 0x690);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                        if (call.callGuest(8, 0x121648, 0x16b60c))
                            return;
                    L16b60c:
                        f[2] = DC_MEMBER(EdMoveCharaFrame, hitPos.y, call.ram, call.sp() + 0x2d4);
                        f[1] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2c4), f[2]);
                        r[2].ud[0] = 0x41900000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16b6b0;
                        }
                        f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x694);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16b660;
                        }
                        f[1] = f[1] ^ 0x80000000;
                    L16b660:
                        r[2].ud[0] = 0x3f000000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L16b6b0;
                        }
                        f[1] = bozo::fadd(call.ctx, 0x41900000u, f[2]);
                        r[2].ud[0] = sx(call.sp() + 0x2c4);
                        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[1];
                        f[1] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, y, call.ram, call.sp() + 0x2e4));
                        f[0] = gpWord(call, -0x7de8);
                        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x124bb0, 0x16b6b0)) // CCamera::SetHeight
                            return;
                    }
                L16b6b0:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124b80, 0x16b6bc))
                        return;
                L16b6bc:
                    r[2].ud[0] = 0x3f000000;
                    f[2] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x78d8), f[2]);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16b704;
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bc0, 0x16b6e8))
                        return;
                L16b6e8:
                    r[2].ud[0] = 0x42700000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16b7c8;
                    }
                L16b704:
                    r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, onDoor, call.ram, call.sp() + 0xf0));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, hitCount, call.ram, call.sp() + 0x11c));
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[4] = r[17];
                            f[12] = gpWord(call, -0x78d8);
                            if (call.callGuest(8, 0x124b70, 0x16b72c)) // CCamera::SetDistance
                                return;
                        L16b72c:
                            r[2].ud[0] = 0x41200000;
                            f[12] = r[2].uw[0];
                            r[4] = r[17];
                            if (call.callGuest(8, 0x124bb0, 0x16b740)) // CCamera::SetHeight
                                return;
                        L16b740:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x124b40, 0x16b74c))
                                return;
                        L16b74c:
                            r[4] = r[17];
                            f[12] = f[0];
                            if (call.callGuest(8, 0x124b30, 0x16b75c)) // CCamera::SetAngleSoon
                                return;
                        L16b75c:
                            r[4] = r[17];
                            f[12] = gpWord(call, -0x7dcc);
                            if (call.callGuest(8, 0x124b50, 0x16b76c))
                                return;
                        L16b76c:
                            r[3].ud[0] = sx(world().mapNo);
                            r[2].ud[0] = 0x23;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x2c8);
                                r[2].ud[0] = 0x43480000;
                                f[0] = r[2].uw[0];
                                {
                                    const bool c = bozo::ps2f::le(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L16b7b0;
                                }
                                r[4] = r[17];
                                f[12] = gpWord(call, -0x7dcc);
                                if (call.callGuest(8, 0x124b30, 0x16b7b0)) // CCamera::SetAngleSoon
                                    return;
                            }
                        L16b7b0:
                            r[4] = r[17];
                            r[5].ud[0] = sx(0xffffffff);
                            r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[17].uw[0]) + 0x8));
                            if (call.callGuest(8, r[25].uw[0], 0x16b7c8))
                                return;
                        }
                    }
                }
            }
        }
    L16b7c8:
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] == 0)
        {
            if (r[19].ud[0] == 0)
            {
                r[16] = {};
                if (call.callGuest(8, 0x1699f0, 0x16b7e8)) // GetRXf
                    return;
            L16b7e8:
                f[22] = f[0];
                if (call.callGuest(8, 0x169a30, 0x16b7f4)) // GetRYf
                    return;
            L16b7f4:
                f[25] = f[0];
                r[2].ud[0] = sx(w.edDebugCamera);
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bc0, 0x16b810))
                        return;
                L16b810:
                    r[2].ud[0] = 0x41f00000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16b854;
                    }
                    f[12] = f[25] ^ 0x80000000;
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bd0, 0x16b83c))
                        return;
                L16b83c:
                }
                else
                {
                    f[12] = f[25] ^ 0x80000000;
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bd0, 0x16b854))
                        return;
                }
            L16b854:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[22], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L16b88c;
                }
                if (r[22].ud[0] != 0)
                {
                    f[1] = f[22] ^ 0x80000000;
                    f[0] = gpWord(call, -0x7e10);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124b50, 0x16b88c))
                        return;
                }
            L16b88c:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[22], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L16b8c4;
                }
                if (r[20].ud[0] != 0)
                {
                    f[1] = f[22] ^ 0x80000000;
                    f[0] = gpWord(call, -0x7e10);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124b50, 0x16b8c4))
                        return;
                }
            L16b8c4:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[0], f[22]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L16b948;
                }
                if (r[22].ud[0] != 0)
                {
                    r[4].ud[0] = 8;
                    if (call.callGuest(8, 0x169af0, 0x16b8f0)) // PadOn
                        return;
                L16b8f0:
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[17];
                        f[12] = gpWord(call, -0x7dc8);
                        if (call.callGuest(8, 0x124b50, 0x16b908))
                            return;
                    L16b908:
                        goto L16b948;
                    }
                }
                if (r[20].ud[0] != 0)
                {
                    r[4].ud[0] = 4;
                    if (call.callGuest(8, 0x169af0, 0x16b924)) // PadOn
                        return;
                L16b924:
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[17];
                        f[12] = gpWord(call, -0x7e88);
                        if (call.callGuest(8, 0x124b50, 0x16b93c))
                            return;
                    L16b93c:
                        goto L16b948;
                    }
                }
                r[16].ud[0] = 1;
            L16b948:
                r[4] = r[17];
                if (call.callGuest(8, 0x124b80, 0x16b954))
                    return;
            L16b954:
                f[1] = w.edMoveRange;
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L16b99c;
                }
                r[4] = r[17];
                if (call.callGuest(8, 0x124b80, 0x16b974))
                    return;
            L16b974:
                f[1] = (bozo::fsub(call.ctx, f[0], w.edMoveRange)) ^ 0x80000000;
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x124b90, 0x16b99c))
                    return;
            L16b99c:
                r[4] = r[17];
                if (call.callGuest(8, 0x124b80, 0x16b9a8))
                    return;
            L16b9a8:
                f[1] = gpWord(call, -0x78d8);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L16b9f0;
                }
                r[4] = r[17];
                if (call.callGuest(8, 0x124b80, 0x16b9c8))
                    return;
            L16b9c8:
                f[1] = (bozo::fsub(call.ctx, f[0], gpWord(call, -0x78d8))) ^ 0x80000000;
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x124b90, 0x16b9f0))
                    return;
            L16b9f0:
                if (r[16].ud[0] != 0)
                {
                    f[22] = f[24];
                    f[0] = gpWord(call, -0x7dd0);
                    {
                        const bool c = bozo::ps2f::le(f[23], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16baa0;
                    }
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[24], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16ba48;
                    }
                    r[2].ud[0] = 0x3f000000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[24], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16ba48;
                    }
                    f[24] = f[0];
                L16ba48:
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[24], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16ba80;
                    }
                    r[2].ud[0] = 0xffffffffbf000000ull;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[24], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16ba80;
                    }
                    f[24] = f[0];
                L16ba80:
                    if (r[22].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x3f000000;
                        f[24] = r[2].uw[0];
                    }
                    if (r[20].ud[0] == 0)
                    {
                        r[2].ud[0] = 0xffffffffbf000000ull;
                        f[24] = r[2].uw[0];
                    }
                L16baa0:
                    r[4].ud[0] = sx(call.sp() + 0x170);
                    if (call.callGuest(8, 0x123560, 0x16baac))
                        return;
                L16baac:
                    f[1] = bozo::fdiv(call.ctx, f[0], gpWord(call, -0x7e04));
                    r[2].ud[0] = 0x40000000;
                    f[24] = bozo::fmul(call.ctx, f[24], bozo::fdiv(call.ctx, f[1], r[2].uw[0]));
                    f[0] = gpWord(call, -0x7f80);
                    {
                        const bool c = bozo::ps2f::le(f[24], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16bb40;
                    }
                    if (r[22].ud[0] != 0)
                    {
                        f[0] = gpWord(call, -0x7e2c);
                        {
                            const bool c = bozo::ps2f::lt(f[22], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16bafc;
                        }
                        f[22] = f[0];
                    L16bafc:
                        r[2].ud[0] = 0x3f800000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[22], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L16bb1c;
                        }
                        f[22] = f[0];
                    L16bb1c:
                        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7dc8), f[22]);
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x124b50, 0x16bb40))
                            return;
                    }
                L16bb40:
                    f[0] = gpWord(call, -0x7dc4);
                    {
                        const bool c = bozo::ps2f::lt(f[24], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16bbb8;
                    }
                    if (r[20].ud[0] != 0)
                    {
                        f[0] = gpWord(call, -0x7dc0);
                        {
                            const bool c = bozo::ps2f::le(f[22], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L16bb74;
                        }
                        f[22] = f[0];
                    L16bb74:
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[22], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16bb94;
                        }
                        f[22] = f[0];
                    L16bb94:
                        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7dc8), f[22]);
                        r[2].ud[0] = 0x40000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x124b50, 0x16bbb8))
                            return;
                    }
                }
            L16bbb8:
                r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, canMove, call.ram, call.sp() + 0x100));
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[17];
                    f[12] = gpWord(call, -0x78d8);
                    if (call.callGuest(8, 0x124b70, 0x16bbd4)) // CCamera::SetDistance
                        return;
                }
            L16bbd4:
                r[2].ud[0] = sx(w.edDebugCamera);
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bc0, 0x16bbec))
                        return;
                L16bbec:
                    r[2].ud[0] = 0x42700000;
                    f[12] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[12]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16bc14;
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bb0, 0x16bc14)) // CCamera::SetHeight
                        return;
                L16bc14:
                    f[22] = 0x40a00000;
                    r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, onDoor, call.ram, call.sp() + 0xf0));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x420c0000;
                        f[22] = r[2].uw[0];
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bc0, 0x16bc3c))
                        return;
                L16bc3c:
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[22]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16bc5c;
                    }
                    r[4] = r[17];
                    f[12] = f[22];
                    if (call.callGuest(8, 0x124bb0, 0x16bc5c)) // CCamera::SetHeight
                        return;
                L16bc5c:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bc0, 0x16bc68))
                        return;
                L16bc68:
                    r[2].ud[0] = 0x40a00000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16bd54;
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bc0, 0x16bc90))
                        return;
                L16bc90:
                    f[1] = bozo::fsub(call.ctx, f[0], f[22]);
                    f[1] = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7dbc));
                    f[0] = gpWord(call, -0x7db8);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16bcb4;
                    }
                    f[1] = f[0];
                L16bcb4:
                    r[2].ud[0] = 0x3f000000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16bcd4;
                    }
                    f[1] = f[0];
                L16bcd4:
                    f[12] = f[1] ^ 0x80000000;
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bd0, 0x16bce4))
                        return;
                L16bce4:
                }
                else
                {
                    r[4].ud[0] = 0x1000;
                    if (call.callGuest(8, 0x169af0, 0x16bcf8)) // PadOn
                        return;
                L16bcf8:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x260000;
                        f[1] = edMoveReference(call.ram).y;
                        r[2].ud[0] = 0x40000000;
                        f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
                        r[1].ud[0] = 0x260000;
                        edMoveReference(call.ram).y = f[0];
                    }
                    r[4].ud[0] = 0x4000;
                    if (call.callGuest(8, 0x169af0, 0x16bd2c)) // PadOn
                        return;
                L16bd2c:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x260000;
                        f[1] = edMoveReference(call.ram).y;
                        r[2].ud[0] = 0x40000000;
                        f[0] = bozo::fsub(call.ctx, f[1], r[2].uw[0]);
                        r[1].ud[0] = 0x260000;
                        edMoveReference(call.ram).y = f[0];
                    }
                }
            L16bd54:
                r[2].ud[0] = sb(w.edMovePressWaitSet);
                if (r[2].ud[0] == 0)
                {
                    w.edMovePressWait = 0;
                    r[2].ud[0] = 1;
                    w.edMovePressWaitSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[4].ud[0] = 0x20;
                if (call.callGuest(8, 0x169af0, 0x16bd78)) // PadOn
                    return;
            L16bd78:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(world().edDebugMove);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1e;
                        w.edMovePressWait = r[2].uw[0];
                    }
                }
                r[2].ud[0] = sx(w.edMovePressWait);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[4] = r[18];
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotation, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x78));
                    if (call.callGuest(8, r[25].uw[0], 0x16bdb4))
                        return;
                L16bdb4:
                    f[12] = word(call, r[2].uw[0] + 0x4);
                    if (call.callGuest(8, 0x111240, 0x16bdc0)) // fptodp
                        return;
                L16bdc0:
                    r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                    r[4] = r[2];
                    if (call.callGuest(8, 0x10fe10, 0x16bdd0)) // dpsub
                        return;
                L16bdd0:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x16bddc)) // dptofp
                        return;
                L16bddc:
                    f[22] = f[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124b40, 0x16bdec))
                        return;
                L16bdec:
                    f[12] = f[22];
                    f[13] = f[0];
                    f[14] = gpWord(call, -0x7f80);
                    if (call.callGuest(8, 0x123b30, 0x16be00)) // AngleCmp
                        return;
                L16be00:
                    r[16] = r[2];
                    if (sd(r[16].ud[0]) < 0)
                    {
                        if (r[22].ud[0] != 0)
                        {
                            r[4] = r[17];
                            f[12] = gpWord(call, -0x7dac);
                            if (call.callGuest(8, 0x124b50, 0x16be24))
                                return;
                        L16be24:
                            goto L16be30;
                        }
                        w.edMovePressWait = 0;
                    }
                L16be30:
                    if (sd(r[16].ud[0]) > 0)
                    {
                        if (r[20].ud[0] != 0)
                        {
                            r[4] = r[17];
                            f[12] = gpWord(call, -0x7f80);
                            if (call.callGuest(8, 0x124b50, 0x16be50))
                                return;
                        L16be50:
                            goto L16be5c;
                        }
                        w.edMovePressWait = 0;
                    }
                L16be5c:
                    if (r[16].ud[0] == 0)
                    {
                        w.edMovePressWait = 0;
                    }
                }
                r[2].ud[0] = sx(w.edMovePressWait);
                w.edMovePressWait = r[2].uw[0] - 0x1;
                r[2].ud[0] = sx(w.edMovePressWait);
                if (sd(r[2].ud[0]) < 0)
                {
                    w.edMovePressWait = 0;
                }
            }
        }
        r[4] = r[18];
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d25b90;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x198cc0, 0x16be9c)) // EdSearchNearNPC
            return;
    L16be9c:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[4].ud[0] = 1;
            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(0x1d26ff8u + r[3].uw[0]);
            DC_MEMBER(CNPCharacter, word1468, call.ram, r[2].uw[0]) = r[4].uw[0];
        }
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
        if (r[2].ud[0] == 0)
        {
            r[20] = {};
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x6a0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x16befc))
                return;
        L16befc:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x6b0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x16bf14))
                return;
        L16bf14:
            r[22].ud[0] = sx(0xffffffff);
            r[30] = r[22];
            r[1].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(edMoveCharaInfo(call.ram).eventPoints);
            r[1].ud[0] = 0x1d20000;
            r[5].ud[0] = sx(edMoveCharaInfo(call.ram).eventPointsNum);
            r[1].ud[0] = 0x1d20000;
            edMoveCharaInfo(call.ram).eventHit = 0;
            r[2].ud[0] = 0x1d20000;
            r[21].ud[0] = 0x1d196a0;
            r[6] = r[21];
            r[7].ud[0] = sx(call.sp() + 0x6a0);
            r[8].ud[0] = sx(call.sp() + 0x6b0);
            f[12] = f[20];
            if (call.callGuest(8, 0x184350, 0x16bf54)) // EdGetEvent
                return;
        L16bf54:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(EdEventParam, kind, call.ram, r[21].uw[0]));
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 0x40;
                    if (call.callGuest(8, 0x169b30, 0x16bf78)) // PadDown
                        return;
                L16bf78:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(w.edViewMode);
                        if (r[2].ud[0] != 0)
                        {
                            if (r[19].ud[0] == 0)
                                goto L16c080;
                        }
                        r[2].ud[0] = sx(DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0]));
                        r[23].ud[0] = sx(DC_FIELD(EdEventPoint, side, call.ram, r[2].uw[0]));
                        r[4] = r[23];
                        if (call.callGuest(8, 0x1732e0, 0x16bfa8)) // EdCheckGetItem
                            return;
                    L16bfa8:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx(DC_FIELD(EdEventPoint, mapFlag, call.ram, r[2].uw[0]));
                            r[5].ud[0] = 1;
                            if (call.callGuest(8, 0x178090, 0x16bfc4)) // EdSetMapFlag
                                return;
                        L16bfc4:
                            r[20].ud[0] = sx(0xffffffff);
                            r[2].ud[0] = sx(DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0]));
                            r[4].ud[0] = sx(DC_FIELD(EdEventPoint, side, call.ram, r[2].uw[0]));
                            if (call.callGuest(8, 0x2255d0, 0x16bfd8)) // GetAddAttachItem
                                return;
                        L16bfd8:
                            if (r[2].ud[0] != 0)
                            {
                                if (call.callGuest(8, 0x1046f8, 0x16bfe8))
                                    return;
                            L16bfe8:
                                r[3].ud[0] = 3;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                r[2].ud[0] = call.ctx->hi;
                                r[20].ud[0] = sx(r[2].uw[0] + 0x1);
                            }
                            r[2].ud[0] = sx(DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0]));
                            r[4] = r[23];
                            r[5].ud[0] = sx(DC_FIELD(EdEventPoint, value20, call.ram, r[2].uw[0]));
                            r[6] = r[20];
                            if (call.callGuest(8, 0x1730a0, 0x16c018))
                                return;
                        L16c018:
                            r[2].ud[0] = sx(DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0]));
                            r[4] = r[23];
                            r[5].ud[0] = sx(DC_FIELD(EdEventPoint, value20, call.ram, r[2].uw[0]));
                            r[6] = r[20];
                            r[7].ud[0] = 0x28;
                            if (call.callGuest(8, 0x173a70, 0x16c034)) // EdItemGetMes
                                return;
                        L16c034:
                            r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                            r[5].ud[0] = sx(r[21].uw[0] + 0x30);
                            if (call.callGuest(8, 0x173ac0, 0x16c044))
                                return;
                        L16c044:
                            r[4].ud[0] = 0x99;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x16c058))
                                return;
                        L16c058:
                            goto L16c080;
                        }
                        r[4] = r[2];
                        if (call.callGuest(8, 0x160600, 0x16c06c)) // DontGetItemMes
                            return;
                    L16c06c:
                        r[4].ud[0] = 0x99;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x16c080))
                            return;
                    }
                }
            L16c080:
                r[3].ud[0] = sx(DC_FIELD(EdEventParam, kind, call.ram, r[21].uw[0]));
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(DC_FIELD(EdEventPoint, side, call.ram, DC_FIELD(EdEventParam, point, call.ram, r[21].uw[0])));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[22] = r[2];
                    }
                }
                r[2].ud[0] = 4;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L16c108;
                }
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1d40000;
                edEventInfo(call.ram).exclamationMark = r[2].uw[0];
                r[4].ud[0] = 0x40;
                if (call.callGuest(8, 0x169b30, 0x16c0d4)) // PadDown
                    return;
            L16c0d4:
                if (r[2].ud[0] != 0)
                {
                    if (r[19].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(w.edViewMode);
                        if (r[2].ud[0] != 0)
                            goto L16c108;
                    }
                    r[2].ud[0] = 0x1d40000;
                    r[4].ud[0] = 0x1d3d1d0;
                    r[5] = r[21];
                    if (call.callGuest(8, 0x16d720, 0x16c104)) // EdInitHashigo
                        return;
                L16c104:
                    r[30].ud[0] = 1;
                }
            L16c108:
                r[20].ud[0] = 1;
                r[1].ud[0] = 0x1d20000;
                edMoveCharaInfo(call.ram).eventHit = r[20].uw[0];
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = sx(0xffffffff);
            }
            if (r[20].ud[0] == 0)
            {
                r[2].ud[0] = sx(w.edViewMode);
                if (r[2].ud[0] != 0)
                {
                    if (r[19].ud[0] == 0)
                        goto L16c1c0;
                }
                if (sd(r[16].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
                    r[2].ud[0] = 0x1d30000;
                    r[21].ud[0] = sx(0x1d32a30u + r[3].uw[0]);
                    r[2].ud[0] = sx(word(call, r[21].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = 0x1d30000;
                        r[2].ud[0] = sx(0x1d32a34u + r[3].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                            r[2].ud[0] = 0x1d20000;
                            r[2].ud[0] = 0x1d25b90;
                            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[5].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x198f90, 0x16c1b0)) // EdTalkModeInit
                                return;
                        L16c1b0:
                            if (r[2].ud[0] != 0)
                            {
                                r[22].ud[0] = sx(word(call, r[21].uw[0]));
                                r[20].ud[0] = 1;
                            }
                        }
                    }
                }
            }
        L16c1c0:
            if (r[20].ud[0] == 0)
            {
                r[4].ud[0] = 0x40;
                if (call.callGuest(8, 0x169b30, 0x16c1d4)) // PadDown
                    return;
            L16c1d4:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.edViewMode);
                    if (r[2].ud[0] != 0)
                    {
                        if (r[19].ud[0] == 0)
                            goto L16c25c;
                    }
                    r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, eventLock, call.ram, call.sp() + 0xd0));
                    if (r[2].ud[0] == 0)
                    {
                        if (sd(r[16].ud[0]) < 0)
                            goto L16c248;
                        r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                        r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                        r[2].ud[0] = 0x1d20000;
                        r[2].ud[0] = 0x1d25b90;
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x198f90, 0x16c230)) // EdTalkModeInit
                            return;
                    L16c230:
                        if (r[2].ud[0] != 0)
                        {
                            r[22].ud[0] = 0x100;
                            r[20].ud[0] = 1;
                            goto L16c25c;
                        L16c248:
                            r[2].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, eventPoly, call.ram, call.sp() + 0xec));
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[22] = r[2];
                                r[20].ud[0] = 1;
                            }
                        }
                    }
                }
            }
        L16c25c:
            r[1].ud[0] = 0x1d20000;
            edMoveCharaInfo(call.ram).event = r[22].uw[0];
            r[1].ud[0] = 0x1d20000;
            edMoveCharaInfo(call.ram).systemEvent = r[30].uw[0];
            r[1].ud[0] = 0x1d20000;
            edMoveCharaInfo(call.ram).started = r[20].uw[0];
        }
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[20] = r[2].uw[0];
        f[22] = f[20];
        r[16] = {};
        r[2].ud[0] = sb(w.edMoveBgmSet);
        if (r[2].ud[0] == 0)
        {
            w.edMoveBgm = 0;
            r[2].ud[0] = 1;
            w.edMoveBgmSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sb(w.edMoveUnusedSet);
        if (r[2].ud[0] == 0)
        {
            w.edMoveUnused = 0;
            r[2].ud[0] = 1;
            w.edMoveUnusedSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x169d80, 0x16c2d0)) // EdViewModeOff
                return;
        L16c2d0:
            r[2].ud[0] = sx(world().edDebugMove);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x42200000;
                f[12] = r[2].uw[0];
                r[4] = r[17];
                if (call.callGuest(8, 0x124bb0, 0x16c2f0)) // CCamera::SetHeight
                    return;
            }
        L16c2f0:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x6c0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x16c308))
                return;
        L16c308:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x6d0);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x16c320))
                return;
        L16c320:
            r[4].ud[0] = sx(call.sp() + 0x6e0);
            if (call.callGuest(8, 0x1aa180, 0x16c32c)) // FishLineGetUki
                return;
        L16c32c:
            r[4].ud[0] = sx(call.sp() + 0x7d4);
            if (call.callGuest(8, 0x1a9570, 0x16c338))
                return;
        L16c338:
            r[20] = r[2];
            r[2].ud[0] = sb(w.edMoveStateFramesSet);
            if (r[2].ud[0] == 0)
            {
                w.edMoveStateFrames = 0;
                r[2].ud[0] = 1;
                w.edMoveStateFramesSet = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[2].ud[0] = sb(w.edMoveFishFramesSet);
            if (r[2].ud[0] == 0)
            {
                w.edMoveFishFrames = 0;
                r[2].ud[0] = 1;
                w.edMoveFishFramesSet = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[4].ud[0] = sx(w.edFishState);
            r[1].ud[0] = r[4].ud[0] < 0xd ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29a230;
                r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
                {
                    const uint32_t target = r[2].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x16c398: goto L16c398;
                    case 0x16c3c4: goto L16c3c4;
                    case 0x16c4c0: goto L16c4c0;
                    case 0x16c4ec: goto L16c4ec;
                    case 0x16c560: goto L16c560;
                    case 0x16c758: goto L16c758;
                    case 0x16c83c: goto L16c83c;
                    case 0x16c9b8: goto L16c9b8;
                    case 0x16cc68: goto L16cc68;
                    case 0x16ccb4: goto L16ccb4;
                    case 0x16cb5c: goto L16cb5c;
                    case 0x16cd44: goto L16cd44;
                    case 0x16cfd0: goto L16cfd0;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L16c398:
                r[2].ud[0] = 1;
                w.edFishState = r[2].uw[0];
                if (call.callGuest(8, 0x1a98c0, 0x16c3a8))
                    return;
            L16c3a8:
                r[4].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a97b0, 0x16c3b4))
                    return;
            L16c3b4:
                w.edMoveFishFrames = 0;
                w.edMoveStateFrames = 0;
                goto L16d0a8;
            L16c3c4:
                r[2].ud[0] = sx(w.edMoveStateFrames);
                r[1].ud[0] = sd(r[2].ud[0]) < 121 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1a9030, 0x16c3dc))
                        return;
                L16c3dc:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x1739b0, 0x16c3e8))
                        return;
                }
            L16c3e8:
                r[4].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1a97b0, 0x16c3f4))
                    return;
            L16c3f4:
                r[4].ud[0] = 0x40;
                r[5].ud[0] = 0xffff;
                if (call.callGuest(8, 0x169990, 0x16c404))
                    return;
            L16c404:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 2;
                    w.edFishState = r[2].uw[0];
                    w.edMoveStateFrames = 0;
                }
                r[4].ud[0] = 0x20;
                r[5].ud[0] = 0xffff;
                if (call.callGuest(8, 0x169990, 0x16c428))
                    return;
            L16c428:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d20000;
                    edMoveCharaInfo(call.ram).event = 0x85;
                    r[1].ud[0] = 0x1d20000;
                    edMoveCharaInfo(call.ram).systemEvent = 0xffffffff;
                    r[1].ud[0] = 0x1d20000;
                    edMoveCharaInfo(call.ram).started = 1;
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                }
                r[4].ud[0] = 0x80;
                r[5].ud[0] = 0xffff;
                if (call.callGuest(8, 0x169990, 0x16c474))
                    return;
            L16c474:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d20000;
                    edMoveCharaInfo(call.ram).event = 0x86;
                    r[1].ud[0] = 0x1d20000;
                    edMoveCharaInfo(call.ram).systemEvent = 0xffffffff;
                    r[1].ud[0] = 0x1d20000;
                    edMoveCharaInfo(call.ram).started = 1;
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = 0x3f800000;
                f[20] = r[2].uw[0];
                goto L16d0a8;
            L16c4c0:
                DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 4;
                DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 6;
                r[2].ud[0] = 0xffffffffbf800000ull;
                DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 3;
                w.edFishState = r[2].uw[0];
                w.edMoveStateFrames = 0;
                goto L16d0a8;
            L16c4ec:
                w.edKeyLock = 1;
                r[3].ud[0] = sx(w.edMoveStateFrames);
                r[2].ud[0] = 0x5a;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    f[12] = r[2].uw[0];
                    f[13] = f[12];
                    r[4].ud[0] = 0x190;
                    r[5].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x15a820, 0x16c524)) // SndSePlay
                        return;
                }
            L16c524:
                r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 5;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 4;
                    w.edFishState = r[2].uw[0];
                    w.edMoveStateFrames = 0;
                    w.edMoveFishFrames = 0;
                    goto L16d0a8;
                L16c560:
                    if (call.callGuest(8, 0x1a9030, 0x16c568))
                        return;
                L16c568:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x173a20, 0x16c574)) // EdFishingAngleHelpMEs
                        return;
                L16c574:
                    r[2].ud[0] = 1;
                    w.edKeyLock = r[2].uw[0];
                    r[3].ud[0] = sx(w.edMoveFishFrames);
                    r[1].ud[0] = sd(r[3].ud[0]) < 600 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 5;
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                    }
                    else
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < 1200 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0xe;
                            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                            r[2].ud[0] = 0xffffffffbf800000ull;
                            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                            goto L16c630;
                        }
                        r[2].ud[0] = 0x4b0;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0xf;
                            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 6;
                            r[2].ud[0] = 0xffffffffbf800000ull;
                            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        }
                        r[2].ud[0] = sx(w.edMoveFishFrames);
                        r[1].ud[0] = sd(r[2].ud[0]) < 1251 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 5;
                                DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 4;
                                r[2].ud[0] = 0xffffffffbf800000ull;
                                DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                                w.edMoveFishFrames = 0;
                            }
                        }
                    }
                L16c630:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b710, 0x16c640))
                        return;
                L16c640:
                    f[23] = f[0] ^ 0x80000000;
                    r[16].ud[0] = sx(call.sp() + 0x6d4);
                    f[12] = DC_MEMBER(EdMoveCharaFrame, cameraTurn.y, call.ram, r[16].uw[0]);
                    f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7f80), f[23]);
                    f[13] = bozo::fadd(call.ctx, f[12], f[0]);
                    f[14] = gpWord(call, -0x7da0);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x16c668)) // AngleInterpolate
                        return;
                L16c668:
                    DC_MEMBER(EdMoveCharaFrame, cameraTurn.y, call.ram, r[16].uw[0]) = f[0];
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x6d0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x34));
                    if (call.callGuest(8, r[25].uw[0], 0x16c684))
                        return;
                L16c684:
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[23]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16c6b4;
                    }
                    w.edMoveFishFrames = 0;
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0xd;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                L16c6b4:
                    r[4].ud[0] = 0x40;
                    r[5].ud[0] = 0xffff;
                    if (call.callGuest(8, 0x169990, 0x16c6c4))
                        return;
                L16c6c4:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(w.edMoveStateFrames);
                        r[1].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            goto L16c718;
                        if (call.callGuest(8, 0x1aa1e0, 0x16c6e4)) // FishingCheckUkiHook
                            return;
                    L16c6e4:
                        if (r[2].ud[0] == 0)
                            goto L16c718;
                    }
                    w.edFishState = 5;
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 7;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 6;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                    w.edMoveStateFrames = 0;
                    goto L16c740;
                L16c718:
                    r[2].ud[0] = 7;
                    if (r[20].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 6;
                        w.edFishState = r[2].uw[0];
                    }
                    r[2].ud[0] = 8;
                    if (r[20].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        w.edFishState = r[2].uw[0];
                    }
                L16c740:
                    r[2].ud[0] = sx(w.edMoveFishFrames);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    w.edMoveFishFrames = r[2].uw[0];
                    r[16].ud[0] = 1;
                    goto L16d0a8;
                L16c758:
                    r[3].ud[0] = sx(w.edMoveStateFrames);
                    r[2].ud[0] = 0x28;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = sx(call.sp() + 0x6f0);
                        if (call.callGuest(8, 0x1aa1b0, 0x16c774)) // FishLineGetHook
                            return;
                    L16c774:
                        if (call.callGuest(8, 0x1a91d0, 0x16c77c)) // FishingGetWaterLevel
                            return;
                    L16c77c:
                        r[2].ud[0] = 0x40a00000;
                        f[1] = bozo::fadd(call.ctx, r[2].uw[0], f[0]);
                        f[0] = DC_MEMBER(EdMoveCharaFrame, hookPos.y, call.ram, call.sp() + 0x6f4);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L16c7c0;
                        }
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        f[12] = r[2].uw[0];
                        f[13] = f[12];
                        r[4].ud[0] = 0x192;
                        r[5].ud[0] = sx(call.sp() + 0x6e0);
                        if (call.callGuest(8, 0x15a820, 0x16c7c0)) // SndSePlay
                            return;
                    }
                L16c7c0:
                    r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 1;
                        w.edFishState = r[2].uw[0];
                        w.edMoveFishFrames = 0;
                    }
                    r[2].ud[0] = sx(w.edMoveStateFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1e);
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        f[0] = gpWord(call, -0x7ddc);
                        f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                    }
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16d0a8;
                    }
                    f[20] = f[0];
                    goto L16d0a8;
                L16c83c:
                    if (call.callGuest(8, 0x1a9030, 0x16c844))
                        return;
                L16c844:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x173a20, 0x16c850)) // EdFishingAngleHelpMEs
                        return;
                L16c850:
                    r[2].ud[0] = 8;
                    if (r[20].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        w.edFishState = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = 7;
                        if (r[20].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 4;
                            w.edFishState = r[2].uw[0];
                            w.edMoveStateFrames = 0;
                            w.edMoveFishFrames = 0;
                        }
                    }
                    r[4].ud[0] = 0x40;
                    r[5].ud[0] = 0xffff;
                    if (call.callGuest(8, 0x169990, 0x16c898))
                        return;
                L16c898:
                    if (r[2].ud[0] != 0)
                    {
                        w.edFishState = 9;
                        r[2].ud[0] = 6;
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = r[2].uw[0];
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        w.edMoveStateFrames = 0;
                        f[12] = r[2].uw[0];
                        f[13] = f[12];
                        r[4].ud[0] = 0x192;
                        r[5].ud[0] = sx(call.sp() + 0x6e0);
                        if (call.callGuest(8, 0x15a820, 0x16c8dc)) // SndSePlay
                            return;
                    L16c8dc:
                        if (call.callGuest(8, 0x1046f8, 0x16c8e4))
                            return;
                    L16c8e4:
                        r[3].ud[0] = 0x64;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                        r[2].ud[0] = call.ctx->hi;
                        r[1].ud[0] = sd(r[2].ud[0]) < 20 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x173a30, 0x16c90c))
                                return;
                        L16c90c:
                            if (call.callGuest(8, 0x1a9010, 0x16c914))
                                return;
                        }
                    }
                L16c914:
                    if (call.callGuest(8, 0x1046f8, 0x16c91c))
                        return;
                L16c91c:
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d9c), bozo::ps2f::fromInt(r[2].uw[0]));
                    r[2].ud[0] = 0x4f000000;
                    f[23] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
                    f[0] = gpWord(call, -0x7dac);
                    {
                        const bool c = bozo::ps2f::lt(f[23], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16c9a0;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x700);
                    if (call.callGuest(8, 0x1aa180, 0x16c960)) // FishLineGetUki
                        return;
                L16c960:
                    if (call.callGuest(8, 0x1a91d0, 0x16c968)) // FishingGetWaterLevel
                        return;
                L16c968:
                    DC_MEMBER(EdMoveCharaFrame, floatPos.y, call.ram, call.sp() + 0x704) = f[0];
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 1;
                    r[6].ud[0] = 0x50;
                    r[7].ud[0] = 2;
                    if (call.callGuest(8, 0x12b940, 0x16c988)) // CGamePad::SetVibration
                        return;
                L16c988:
                    r[2].ud[0] = 0x41200000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
                    r[5].ud[0] = sx(call.sp() + 0x700);
                    if (call.callGuest(8, 0x1651c0, 0x16c9a0))
                        return;
                L16c9a0:
                    f[12] = f[23];
                    if (call.callGuest(8, 0x1aa170, 0x16c9ac)) // FishPullHook
                        return;
                L16c9ac:
                    r[16].ud[0] = 1;
                    goto L16d0a8;
                L16c9b8:
                    if (call.callGuest(8, 0x1a9030, 0x16c9c0))
                        return;
                L16c9c0:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x173a20, 0x16c9cc)) // EdFishingAngleHelpMEs
                        return;
                L16c9cc:
                    r[4] = {};
                    if (call.callGuest(8, 0x1a9570, 0x16c9d8))
                        return;
                L16c9d8:
                    r[3].ud[0] = 8;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[2].ud[0] = 4;
                        w.edFishState = r[2].uw[0];
                        w.edMoveFishFrames = 0;
                        if (call.callGuest(8, 0x1046f8, 0x16c9f8))
                            return;
                    L16c9f8:
                        r[3].ud[0] = 0x64;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                        r[2].ud[0] = call.ctx->hi;
                        r[1].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x173a30, 0x16ca20))
                                return;
                        L16ca20:
                            if (call.callGuest(8, 0x1a9010, 0x16ca28))
                                return;
                        }
                    L16ca28:
                        w.edMoveStateFrames = 0;
                        goto L16d0a8;
                    }
                    r[4].ud[0] = 0x40;
                    r[5].ud[0] = 0xffff;
                    if (call.callGuest(8, 0x169990, 0x16ca44))
                        return;
                L16ca44:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        f[12] = r[2].uw[0];
                        f[13] = f[12];
                        r[4].ud[0] = 0x190;
                        r[5].ud[0] = sx(call.sp() + 0x140);
                        if (call.callGuest(8, 0x15a820, 0x16ca6c)) // SndSePlay
                            return;
                    L16ca6c:
                        w.edFishState = 0xa;
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0xc;
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 2;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, fishStatus, call.ram, call.sp() + 0x7d4));
                        if (call.callGuest(8, 0x1a9650, 0x16ca98))
                            return;
                    L16ca98:
                        r[4].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, fishStatus, call.ram, call.sp() + 0x7d4));
                        if (call.callGuest(8, 0x1a96c0, 0x16caa4))
                            return;
                    L16caa4:
                        r[4] = r[2];
                        if (call.callGuest(8, 0x2412e0, 0x16cab0)) // GetFishFileName
                            return;
                    L16cab0:
                        r[16] = r[2];
                        if (r[16].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x13ecc0, 0x16cac4)) // StartReadBG
                                return;
                        L16cac4:
                            r[5].ud[0] = sx(world().readBuffer);
                            r[4] = r[16];
                            r[6] = {};
                            if (call.callGuest(8, 0x13eab0, 0x16cad8))
                                return;
                        }
                    L16cad8:
                        w.edMoveStateFrames = 0;
                    }
                    if (call.callGuest(8, 0x1046f8, 0x16cae4))
                        return;
                L16cae4:
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d94), bozo::ps2f::fromInt(r[2].uw[0]));
                    r[2].ud[0] = 0x4f000000;
                    f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
                    f[23] = (bozo::fadd(call.ctx, gpWord(call, -0x7f80), f[1])) ^ 0x80000000;
                    f[0] = gpWord(call, -0x7d90);
                    {
                        const bool c = bozo::ps2f::lt(f[23], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16cb44;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 1;
                    r[6].ud[0] = 0x64;
                    r[7].ud[0] = 0xa;
                    if (call.callGuest(8, 0x12b940, 0x16cb44)) // CGamePad::SetVibration
                        return;
                L16cb44:
                    f[12] = f[23];
                    if (call.callGuest(8, 0x1aa170, 0x16cb50)) // FishPullHook
                        return;
                L16cb50:
                    r[16].ud[0] = 1;
                    goto L16d0a8;
                L16cb5c:
                    if (call.callGuest(8, 0x1a9010, 0x16cb64))
                        return;
                L16cb64:
                    r[2].ud[0] = sx(w.edMoveStateFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 121 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x13ee30, 0x16cb7c)) // ReadBGSync
                            return;
                    L16cb7c:
                        if (r[2].ud[0] == 0)
                        {
                            r[4] = {};
                            if (call.callGuest(8, 0x13ec60, 0x16cb90)) // GetReadBGFile
                                return;
                        L16cb90:
                            r[20] = r[2];
                            r[16] = {};
                            r[4].ud[0] = sx(call.sp() + 0x710);
                            r[5].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x127b40, 0x16cba8)) // CDataAlloc2_1_::__ct
                                return;
                        L16cba8:
                            if (r[20].ud[0] != 0)
                            {
                                r[16].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[20].uw[0]));
                                r[1].ud[0] = 0x1d20000;
                                r[1].ud[0] = 0x1d20000;
                                r[3].ud[0] = sx(edVillagerBuffer(call.ram).used);
                                r[4].ud[0] = sx(edVillagerBuffer(call.ram).size - r[3].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 4);
                                r[1].ud[0] = 0x1d20000;
                                r[2].ud[0] = sx(edVillagerBuffer(call.ram).base + r[3].uw[0]);
                                DC_MEMBER(CDataAlloc2, base, call.ram, call.sp() + 0x710) = r[2].uw[0];
                                DC_MEMBER(CDataAlloc2, size, call.ram, call.sp() + 0x71c) = r[4].uw[0];
                                DC_MEMBER(CDataAlloc2, used, call.ram, call.sp() + 0x718) = 0;
                            }
                            w.edFishState = 8;
                            r[2].ud[0] = 6;
                            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = r[2].uw[0];
                            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = r[2].uw[0];
                            r[2].ud[0] = 0xffffffffbf800000ull;
                            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                            r[4] = r[16];
                            r[5].ud[0] = sx(call.sp() + 0x710);
                            if (call.callGuest(8, 0x1a9710, 0x16cc10))
                                return;
                        L16cc10:
                            r[4].ud[0] = 0x193;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x16cc24))
                                return;
                        }
                    }
                L16cc24:
                    if (call.callGuest(8, 0x1046f8, 0x16cc2c))
                        return;
                L16cc2c:
                    r[3].ud[0] = 0x28;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[6].ud[0] = sx(r[2].uw[0] + 0x50);
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 1;
                    r[7].ud[0] = 0xa;
                    if (call.callGuest(8, 0x12b940, 0x16cc5c)) // CGamePad::SetVibration
                        return;
                L16cc5c:
                    r[16].ud[0] = 1;
                    goto L16d0a8;
                L16cc68:
                    w.edFishState = 0xb;
                    DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0xa;
                    DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 6;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                    w.edFishMsgCount = 0;
                    r[16].ud[0] = 1;
                    if (call.callGuest(8, 0x159de0, 0x16cc98))
                        return;
                L16cc98:
                    w.edMoveBgm = r[2].uw[0];
                    r[4].ud[0] = 0x3c;
                    r[5] = {};
                    if (call.callGuest(8, 0x159f10, 0x16ccac))
                        return;
                L16ccac:
                    goto L16d0a8;
                L16ccb4:
                    r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        w.edFishState = 1;
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, fishStatus, call.ram, call.sp() + 0x7d4));
                        if (call.callGuest(8, 0x1a97b0, 0x16cce8))
                            return;
                    L16cce8:
                        if (call.callGuest(8, 0x1a98c0, 0x16ccf0))
                            return;
                    L16ccf0:
                        w.edMoveFishFrames = 0;
                    }
                    r[2].ud[0] = sx(w.edMoveStateFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 41 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x28);
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        f[0] = gpWord(call, -0x7ddc);
                        f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                    }
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16d0a8;
                    }
                    f[20] = f[0];
                    goto L16d0a8;
                L16cd44:
                    f[12] = DC_MEMBER(EdMoveCharaFrame, cameraTurn.y, call.ram, call.sp() + 0x6d4);
                    if (call.callGuest(8, 0x123be0, 0x16cd50)) // AngleLimit
                        return;
                L16cd50:
                    r[4] = r[17];
                    f[12] = f[0];
                    if (call.callGuest(8, 0x124b20, 0x16cd60)) // CCamera::SetAngle
                        return;
                L16cd60:
                    r[2].ud[0] = 0x41200000;
                    f[12] = r[2].uw[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bb0, 0x16cd74)) // CCamera::SetHeight
                        return;
                L16cd74:
                    r[2].ud[0] = 0x42200000;
                    f[12] = r[2].uw[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124b70, 0x16cd88)) // CCamera::SetDistance
                        return;
                L16cd88:
                    r[4] = r[17];
                    r[5].ud[0] = sx(0xffffffff);
                    r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[17].uw[0]) + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x16cda0))
                        return;
                L16cda0:
                    r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L16cfc0;
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 8;
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = 0x2f;
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x15b880, 0x16cde4)) // SndSPSePlay
                            return;
                    L16cde4:
                    }
                    else
                    {
                        r[3].ud[0] = sx(w.edFishMsgCount);
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                            goto L16cf7c;
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[3].ud[0] != 0)
                            {
                                goto L16cfc0;
                            }
                            r[4].ud[0] = sx(call.sp() + 0x7d8);
                            r[5].ud[0] = sx(call.sp() + 0x7dc);
                            if (call.callGuest(8, 0x1a9830, 0x16ce28))
                                return;
                        L16ce28:
                            r[20] = r[2];
                            if (sd(r[20].ud[0]) < 0)
                            {
                                r[2].ud[0] = 2;
                                w.edFishMsgCount = r[2].uw[0];
                                goto L16cfc0;
                            }
                            r[2].ud[0] = 5;
                            if (r[20].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x11;
                                if (r[20].ud[0] != r[2].ud[0])
                                    goto L16ce84;
                            }
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0x2f94;
                            r[3].ud[0] = sx(world().saveDataPtr + r[1].uw[0]);
                            r[2].ud[0] = sx(DC_MEMBER(CSaveData, mardanCatches, call.ram, r[3].uw[0]) + 0x1);
                            DC_MEMBER(CSaveData, mardanCatches, call.ram, r[3].uw[0]) = r[2].uw[0];
                            r[4].ud[0] = 1;
                            if (call.callGuest(8, 0x1f12c0, 0x16ce84)) // SetFishMardanGarayanNum
                                return;
                        L16ce84:
                            r[4].ud[0] = sx(world().saveDataPtr);
                            r[5].ud[0] = sx(DC_MEMBER(EdMoveCharaFrame, fishFp, call.ram, call.sp() + 0x7dc));
                            if (call.callGuest(8, 0x157d40, 0x16ce94)) // CSaveData::AddFishingPoint
                                return;
                        L16ce94:
                            f[0] = DC_MEMBER(EdMoveCharaFrame, fishSize, call.ram, call.sp() + 0x7d8);
                            f[12] = bozo::ps2f::fromInt(f[0]);
                            r[4].ud[0] = sx(world().saveDataPtr);
                            r[5] = r[20];
                            if (call.callGuest(8, 0x157dc0, 0x16ceac)) // CSaveData::SetFishingRank
                                return;
                        L16ceac:
                            r[2].ud[0] = sx(w.edFishMsgCount);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.edFishMsgCount = r[2].uw[0];
                            r[4] = r[20];
                            if (call.callGuest(8, 0x1f2e10, 0x16cec4)) // GetFishMsgNo
                                return;
                        L16cec4:
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).textVars[0] = r[2].uw[0];
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).numbers[0] = DC_MEMBER(EdMoveCharaFrame, fishSize, call.ram, call.sp() + 0x7d8);
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).numbers[1] = DC_MEMBER(EdMoveCharaFrame, fishFp, call.ram, call.sp() + 0x7dc);
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).numbers[2] = DC_FIELD(CSaveData, fishingPoints, call.ram, world().saveDataPtr);
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).tailOn = 0;
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).anchorMode = 1;
                            r[2].ud[0] = 0x1d20000;
                            r[4].ud[0] = 0x1d1b550;
                            r[5].ud[0] = 0x7d0;
                            if (call.callGuest(8, 0x150550, 0x16cf1c)) // ClsMes::MakeMesWin
                                return;
                        L16cf1c:
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).anchorMode = 1;
                            r[2].ud[0] = 0x1d20000;
                            r[4].ud[0] = 0x1d1b550;
                            r[5].ud[0] = sx(call.sp() + 0x720);
                            if (call.callGuest(8, 0x14d030, 0x16cf3c)) // ClsMes::AutoSet
                                return;
                        L16cf3c:
                            goto L16cfc0;
                        }
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d1b550;
                        if (call.callGuest(8, 0x173f00, 0x16cf54)) // EdMenuLoop
                            return;
                    L16cf54:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1d20000;
                            editMes1(call.ram).anchorMode = 1;
                            r[2].ud[0] = sx(w.edFishMsgCount);
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            w.edFishMsgCount = r[2].uw[0];
                            goto L16cfc0;
                        L16cf7c:
                            r[4].ud[0] = 0x3c;
                            r[5].ud[0] = sx(w.edMoveBgm);
                            r[6] = {};
                            if (call.callGuest(8, 0x159e40, 0x16cf90))
                                return;
                        L16cf90:
                            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
                            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[3].uw[0];
                            w.edFishState = 0xc;
                            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 9;
                            r[2].ud[0] = 6;
                            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = r[2].uw[0];
                            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[3].uw[0];
                            w.edMoveStateFrames = 0;
                        }
                    }
                L16cfc0:
                    r[2].ud[0] = 0x3f800000;
                    f[22] = r[2].uw[0];
                    goto L16d0a8;
                L16cfd0:
                    f[12] = DC_MEMBER(EdMoveCharaFrame, cameraTurn.y, call.ram, call.sp() + 0x6d4);
                    if (call.callGuest(8, 0x123be0, 0x16cfdc)) // AngleLimit
                        return;
                L16cfdc:
                    r[4] = r[17];
                    f[12] = f[0];
                    if (call.callGuest(8, 0x124b20, 0x16cfec)) // CCamera::SetAngle
                        return;
                L16cfec:
                    r[2].ud[0] = 0x41200000;
                    f[12] = r[2].uw[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124bb0, 0x16d000)) // CCamera::SetHeight
                        return;
                L16d000:
                    r[2].ud[0] = 0x41f00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x124b70, 0x16d014)) // CCamera::SetDistance
                        return;
                L16d014:
                    r[4] = r[17];
                    r[5].ud[0] = sx(0xffffffff);
                    r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[17].uw[0]) + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x16d02c))
                        return;
                L16d02c:
                    r[3].ud[0] = sx(w.edMoveStateFrames);
                    r[2].ud[0] = 0x78;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        if (call.callGuest(8, 0x1a9920, 0x16d044))
                            return;
                    L16d044:
                        r[4].ud[0] = 0x194;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x16d058))
                            return;
                    }
                L16d058:
                    r[3].ud[0] = sx(DC_FIELD(CMainChara, chara.motionState, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
                        DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
                        w.edFishState = 0;
                        if (call.callGuest(8, 0x1a9920, 0x16d084))
                            return;
                    L16d084:
                        r[4].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1a97b0, 0x16d090))
                            return;
                    L16d090:
                        if (call.callGuest(8, 0x1a98c0, 0x16d098))
                            return;
                    }
                L16d098:
                    r[2].ud[0] = 0x3f800000;
                    f[20] = r[2].uw[0];
                    f[22] = f[20];
                }
            }
        L16d0a8:
            if (r[16].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x730);
                if (call.callGuest(8, 0x1aa180, 0x16d0bc)) // FishLineGetUki
                    return;
            L16d0bc:
                r[4].ud[0] = sx(call.sp() + 0x730);
                r[5] = r[4];
                r[6].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x1217a0, 0x16d0d0))
                    return;
            L16d0d0:
                r[2].ud[0] = 0x3f000000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x730);
                r[5] = r[4];
                if (call.callGuest(8, 0x1217e8, 0x16d0e8))
                    return;
            L16d0e8:
                r[4] = r[17];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x730);
                f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x734);
                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x738);
                if (call.callGuest(8, 0x124ae0, 0x16d100))
                    return;
            }
        L16d100:
            r[2].ud[0] = sx(w.edMoveStateFrames);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.edMoveStateFrames = r[2].uw[0];
        }
        else
        {
            w.edFishState = 0;
        }
        r[4] = r[18];
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x16d12c))
            return;
    L16d12c:
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] == 0)
        {
            r[4] = r[18];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x90));
            if (call.callGuest(8, r[25].uw[0], 0x16d14c))
                return;
        }
    L16d14c:
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] == 0)
        {
            r[4] = r[18];
            r[5] = {};
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0x94));
            if (call.callGuest(8, r[25].uw[0], 0x16d170))
                return;
        }
    L16d170:
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(CMainChara, chara.motionNo, call.ram, r[18].uw[0]) = 0;
            DC_FIELD(CMainChara, chara.motionFlags, call.ram, r[18].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CMainChara, chara.motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMoveCharaInfo(call.ram).modeFlag);
        if (r[2].ud[0] != 0)
        {
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x740);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[18].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x16d1b4))
                return;
        L16d1b4:
            r[2].ud[0] = sx(DC_FIELD(CMainChara, chara.rootFrame, call.ram, r[18].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x260000;
                r[2].ud[0] = 0x266eb0;
                r[3].ud[0] = sx(call.sp() + 0x750);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[4].ud[0] = sx(DC_FIELD(CMainChara, chara.rootFrame, call.ram, r[18].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a1f8;
                if (call.callGuest(8, 0x128700, 0x16d1e8))
                    return;
            L16d1e8:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x740);
                    r[6].ud[0] = sx(call.sp() + 0x750);
                    if (call.callGuest(8, 0x128d60, 0x16d204))
                        return;
                }
            L16d204:
                r[4].ud[0] = sx(DC_FIELD(CMainChara, chara.rootFrame, call.ram, r[18].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a200;
                if (call.callGuest(8, 0x128700, 0x16d218))
                    return;
            L16d218:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x770);
                    r[6].ud[0] = sx(call.sp() + 0x750);
                    if (call.callGuest(8, 0x128d60, 0x16d234))
                        return;
                }
            L16d234:
                r[4].ud[0] = sx(DC_FIELD(CMainChara, chara.rootFrame, call.ram, r[18].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a208;
                if (call.callGuest(8, 0x128700, 0x16d248))
                    return;
            L16d248:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x760);
                    r[6].ud[0] = sx(call.sp() + 0x750);
                    if (call.callGuest(8, 0x128d60, 0x16d264))
                        return;
                }
            L16d264:
                r[4].ud[0] = sx(DC_FIELD(CMainChara, chara.rootFrame, call.ram, r[18].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a210;
                if (call.callGuest(8, 0x128700, 0x16d278))
                    return;
            L16d278:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 2;
                    DC_FIELD(CFrame, attr.drawFlags, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                r[4].ud[0] = sx(DC_FIELD(CMainChara, chara.rootFrame, call.ram, r[18].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a220;
                if (call.callGuest(8, 0x128700, 0x16d29c))
                    return;
            L16d29c:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = 2;
                    DC_FIELD(CFrame, attr.drawFlags, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                r[4].ud[0] = sx(call.sp() + 0x770);
                f[12] = f[20];
                if (call.callGuest(8, 0x1aa030, 0x16d2bc)) // FishLineSetUki
                    return;
            L16d2bc:
                r[4].ud[0] = sx(call.sp() + 0x760);
                f[12] = f[22];
                if (call.callGuest(8, 0x1aa0d0, 0x16d2cc)) // FishLineSetHook
                    return;
            }
        L16d2cc:
            if (call.callGuest(8, 0x1a97a0, 0x16d2d4))
                return;
        L16d2d4:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x780);
                if (call.callGuest(8, 0x240fd0, 0x16d2ec)) // C::GetPosition
                    return;
            L16d2ec:
                r[2].ud[0] = 0x3f800000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x780);
                if (call.callGuest(8, 0x1aa0d0, 0x16d300)) // FishLineSetHook
                    return;
            }
        L16d300:
            r[4].ud[0] = sx(call.sp() + 0x790);
            if (call.callGuest(8, 0x1aa180, 0x16d30c)) // FishLineGetUki
                return;
        L16d30c:
            r[4].ud[0] = sx(call.sp() + 0x740);
            r[5] = r[4];
            if (call.callGuest(8, 0x1aa340, 0x16d31c)) // FishLineStep
                return;
        L16d31c:
            if (call.callGuest(8, 0x1a9940, 0x16d324))
                return;
        L16d324:
            r[4].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1aa180, 0x16d330)) // FishLineGetUki
                return;
        L16d330:
            if (call.callGuest(8, 0x1a91d0, 0x16d338)) // FishingGetWaterLevel
                return;
        L16d338:
            f[20] = f[0];
            r[16].ud[0] = sx(call.sp() + 0x7a4);
            f[1] = word(call, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[1], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L16d430;
            }
            f[0] = DC_MEMBER(EdMoveCharaFrame, floatPos2.y, call.ram, call.sp() + 0x794);
            {
                const bool c = bozo::ps2f::lt(f[0], f[20]);
                call.leaveCondition(c);
                if (c)
                    goto L16d430;
            }
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L16d390;
            }
            f[1] = f[1] ^ 0x80000000;
        L16d390:
            f[0] = gpWord(call, -0x7e00);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L16d430;
            }
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[12] = r[2].uw[0];
            f[13] = f[12];
            r[4].ud[0] = 0x191;
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x15a820, 0x16d3c4)) // SndSePlay
                return;
        L16d3c4:
            if (call.callGuest(8, 0x1a91d0, 0x16d3cc)) // FishingGetWaterLevel
                return;
        L16d3cc:
            word(call, r[16].uw[0]) = f[0];
            r[2].ud[0] = 0x41700000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d3e8))
                return;
        L16d3e8:
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d400))
                return;
        L16d400:
            r[2].ud[0] = 0x41c80000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d418))
                return;
        L16d418:
            r[2].ud[0] = 0x41f00000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d430))
                return;
        L16d430:
            f[1] = word(call, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[1], f[20]);
                call.leaveCondition(c);
                if (c)
                    goto L16d4e8;
            }
            f[0] = DC_MEMBER(EdMoveCharaFrame, floatPos2.y, call.ram, call.sp() + 0x794);
            {
                const bool c = bozo::ps2f::le(f[0], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L16d4e8;
            }
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L16d480;
            }
            f[1] = f[1] ^ 0x80000000;
        L16d480:
            f[0] = gpWord(call, -0x7f80);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L16d4e8;
            }
            if (call.callGuest(8, 0x1a91d0, 0x16d49c)) // FishingGetWaterLevel
                return;
        L16d49c:
            word(call, r[16].uw[0]) = f[0];
            r[2].ud[0] = 0x41200000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d4b8))
                return;
        L16d4b8:
            r[2].ud[0] = 0x41700000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d4d0))
                return;
        L16d4d0:
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
            r[5].ud[0] = sx(call.sp() + 0x7a0);
            if (call.callGuest(8, 0x1651c0, 0x16d4e8))
                return;
        }
    L16d4e8:
        if (call.callGuest(8, 0x173b30, 0x16d4f0))
            return;
    L16d4f0:
        f[20] = DC_FIELD(CMainChara, chara.motionFrame, call.ram, r[18].uw[0]);
        r[4] = r[18];
        r[5].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[18].uw[0]));
        if (call.callGuest(8, 0x138220, 0x16d504))
            return;
    L16d504:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, townFootSound, call.ram, r[18].uw[0])));
        r[4] = r[18];
        if (call.callGuest(8, 0x138210, 0x16d514)) // CCharacter::SetFootSoundID
            return;
    L16d514:
        r[2].ud[0] = sx(w.edViewMode);
        if (r[2].ud[0] != 0)
        {
            if (r[19].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMainChara, word11D0, call.ram, r[18].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sb(w.edMoveStrideSet);
                    if (r[2].ud[0] == 0)
                    {
                        w.edMoveStride = 0;
                        r[2].ud[0] = 1;
                        w.edMoveStrideSet = static_cast<uint8_t>(r[2].uw[0]);
                    }
                    f[22] = w.edMoveStride;
                    r[2].ud[0] = sx(call.sp() + 0x164);
                    DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = 0;
                    r[4].ud[0] = sx(call.sp() + 0x160);
                    if (call.callGuest(8, 0x123560, 0x16d564))
                        return;
                L16d564:
                    f[1] = bozo::fadd(call.ctx, w.edMoveStride, f[0]);
                    w.edMoveStride = f[1];
                    r[2].ud[0] = 0x41200000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16d5b0;
                    }
                    {
                        const bool c = bozo::ps2f::le(f[22], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16d5b0;
                    }
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, townFootSound, call.ram, r[18].uw[0])));
                    r[5].ud[0] = 1;
                    r[6].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x15ab90, 0x16d5b0)) // SndPlayFootSound
                        return;
                L16d5b0:
                    f[1] = w.edMoveStride;
                    r[2].ud[0] = 0x41a00000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16d5f4;
                    }
                    {
                        const bool c = bozo::ps2f::le(f[22], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L16d5f4;
                    }
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, townFootSound, call.ram, r[18].uw[0])));
                    r[5] = {};
                    r[6].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x15ab90, 0x16d5f4)) // SndPlayFootSound
                        return;
                L16d5f4:
                    f[1] = w.edMoveStride;
                    r[2].ud[0] = 0x41a00000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L16d618;
                    }
                    w.edMoveStride = 0;
                }
            }
        }
    L16d618:
        r[2].ud[0] = sx(world().editMapList);
        r[4].ud[0] = sx(r[18].uw[0] + 0xcb0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x9a0);
        if (call.callGuest(8, 0x121830, 0x16d62c))
            return;
    L16d62c:
        r[2].ud[0] = sx(world().editMapList);
        r[4].ud[0] = sx(r[18].uw[0] + 0xcc0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x9b0);
        if (call.callGuest(8, 0x121830, 0x16d640))
            return;
    L16d640:
        DC_FIELD(CMainChara, chara.tintTarget, call.ram, r[18].uw[0]) = 0xffffffff;
        DC_FIELD(CMainChara, chara.lightDim, call.ram, r[18].uw[0]) = 0;
        r[3].ud[0] = 0x260000;
        r[3].ud[0] = 0x266ec0;
        r[4].ud[0] = sx(call.sp() + 0x7b0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[3].ud[0] = sx(DC_FIELD(CMainChara, word1230, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMainChara, half1284, call.ram, r[18].uw[0])));
            r[3].ud[0] = 4;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 3;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L16d6b4;
                    }
                    r[3].ud[0] = 1;
                    DC_FIELD(CMainChara, chara.lightDim, call.ram, r[18].uw[0]) = r[3].uw[0];
                    goto L16d6b4;
                }
            }
            r[3].ud[0] = sx(r[4].uw[0] - 0x3);
            DC_FIELD(CMainChara, chara.tintTarget, call.ram, r[18].uw[0]) = r[3].uw[0];
        }
    L16d6b4:
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).motionTimeA = f[21];
        r[1].ud[0] = 0x1d20000;
        edMoveCharaInfo(call.ram).motionTimeB = f[20];
        f[26] = DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x28);
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x24);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x20);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0x1c);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x7e0, saves);
    }
    DC_RESUMES(0x16a160, 0x16a240, 0x16a258, 0x16a278, 0x16a284, 0x16a290, 0x16a2c8, 0x16a338, 0x16a348, 0x16a35c,
               0x16a36c, 0x16a3bc, 0x16a43c, 0x16a4dc, 0x16a4f4, 0x16a518, 0x16a548, 0x16a564, 0x16a5e4, 0x16a5f0,
               0x16a600, 0x16a640, 0x16a6c8, 0x16a710, 0x16a730, 0x16a73c, 0x16a758, 0x16a784, 0x16a810, 0x16a838,
               0x16a7e8, 0x16a884, 0x16a8b0, 0x16a940, 0x16a8c0, 0x16a974, 0x16a98c, 0x16a9c0, 0x16aa08, 0x16aa34,
               0x16aa58, 0x16aa94, 0x16aaac, 0x16ab20, 0x16ab68, 0x16ac14, 0x16ac8c, 0x16ac9c, 0x16ad24, 0x16ad40,
               0x16ad5c, 0x16ad80, 0x16ad90, 0x16ada0, 0x16adb0, 0x16add0, 0x16ae6c, 0x16ae7c, 0x16ae90, 0x16aea4,
               0x16aeb4, 0x16aecc, 0x16aee0, 0x16af58, 0x16af78, 0x16afa0, 0x16afbc, 0x16afd0, 0x16afe8, 0x16aff8,
               0x16b00c, 0x16b02c, 0x16b044, 0x16b054, 0x16b0c0, 0x16b0d4, 0x16b100, 0x16b118, 0x16b12c, 0x16b150,
               0x16b17c, 0x16b18c, 0x16b1b0, 0x16b1cc, 0x16b214, 0x16b22c, 0x16b240, 0x16b264, 0x16b290, 0x16b2a0,
               0x16b2c4, 0x16b2e0, 0x16b340, 0x16b350, 0x16b324, 0x16b3c4, 0x16b3d4, 0x16b420, 0x16b440, 0x16b490,
               0x16b4c4, 0x16b504, 0x16b514, 0x16b540, 0x16b550, 0x16b594, 0x16b5a8, 0x16b5e4, 0x16b60c, 0x16b6b0,
               0x16b6bc, 0x16b6e8, 0x16b72c, 0x16b740, 0x16b74c, 0x16b75c, 0x16b76c, 0x16b7b0, 0x16b7c8, 0x16b7e8,
               0x16b7f4, 0x16b810, 0x16b83c, 0x16b854, 0x16b88c, 0x16b8c4, 0x16b8f0, 0x16b908, 0x16b924, 0x16b93c,
               0x16b954, 0x16b974, 0x16b99c, 0x16b9a8, 0x16b9c8, 0x16b9f0, 0x16baac, 0x16bb40, 0x16bbb8, 0x16bbd4,
               0x16bbec, 0x16bc14, 0x16bc3c, 0x16bc5c, 0x16bc68, 0x16bc90, 0x16bce4, 0x16bcf8, 0x16bd2c, 0x16bd78,
               0x16bdb4, 0x16bdc0, 0x16bdd0, 0x16bddc, 0x16bdec, 0x16be00, 0x16be24, 0x16be50, 0x16be9c, 0x16befc,
               0x16bf14, 0x16bf54, 0x16bf78, 0x16bfa8, 0x16bfc4, 0x16bfd8, 0x16bfe8, 0x16c018, 0x16c034, 0x16c044,
               0x16c058, 0x16c06c, 0x16c080, 0x16c0d4, 0x16c104, 0x16c1b0, 0x16c1d4, 0x16c230, 0x16c2d0, 0x16c2f0,
               0x16c308, 0x16c320, 0x16c32c, 0x16c338, 0x16c398, 0x16c3c4, 0x16c4c0, 0x16c4ec, 0x16c560, 0x16c758,
               0x16c83c, 0x16c9b8, 0x16cc68, 0x16ccb4, 0x16cb5c, 0x16cd44, 0x16cfd0, 0x16c3a8, 0x16c3b4, 0x16c3dc,
               0x16c3e8, 0x16c3f4, 0x16c404, 0x16c428, 0x16c474, 0x16c524, 0x16c568, 0x16c574, 0x16c640, 0x16c668,
               0x16c684, 0x16c6c4, 0x16c6e4, 0x16c774, 0x16c77c, 0x16c7c0, 0x16c844, 0x16c850, 0x16c898, 0x16c8dc,
               0x16c8e4, 0x16c90c, 0x16c914, 0x16c91c, 0x16c960, 0x16c968, 0x16c988, 0x16c9a0, 0x16c9ac, 0x16c9c0,
               0x16c9cc, 0x16c9d8, 0x16c9f8, 0x16ca20, 0x16ca28, 0x16ca44, 0x16ca6c, 0x16ca98, 0x16caa4, 0x16cab0,
               0x16cac4, 0x16cad8, 0x16cae4, 0x16cb44, 0x16cb50, 0x16cb64, 0x16cb7c, 0x16cb90, 0x16cba8, 0x16cc10,
               0x16cc24, 0x16cc2c, 0x16cc5c, 0x16cc98, 0x16ccac, 0x16cce8, 0x16ccf0, 0x16cd50, 0x16cd60, 0x16cd74,
               0x16cd88, 0x16cda0, 0x16cde4, 0x16ce28, 0x16ce84, 0x16ce94, 0x16ceac, 0x16cec4, 0x16cf1c, 0x16cf3c,
               0x16cf54, 0x16cf90, 0x16cfdc, 0x16cfec, 0x16d000, 0x16d014, 0x16d02c, 0x16d044, 0x16d058, 0x16d084,
               0x16d090, 0x16d098, 0x16d0bc, 0x16d0d0, 0x16d0e8, 0x16d100, 0x16d12c, 0x16d14c, 0x16d170, 0x16d1b4,
               0x16d1e8, 0x16d204, 0x16d218, 0x16d234, 0x16d248, 0x16d264, 0x16d278, 0x16d29c, 0x16d2bc, 0x16d2cc,
               0x16d2d4, 0x16d2ec, 0x16d300, 0x16d30c, 0x16d31c, 0x16d324, 0x16d330, 0x16d338, 0x16d3c4, 0x16d3cc,
               0x16d3e8, 0x16d400, 0x16d418, 0x16d430, 0x16d49c, 0x16d4b8, 0x16d4d0, 0x16d4e8, 0x16d4f0, 0x16d504,
               0x16d514, 0x16d564, 0x16d5b0, 0x16d5f4, 0x16d62c, 0x16d640);

    // void EdMoveCharaInit(): the move's words cleared: the view mode (edViewMode), the key lock, the fishing's state
    // and its message count.
    DC_ROUTINE(0x169fd0, "EdMoveCharaInit__Fv", leaf, none)
    {
        World &w = world();
        w.edViewMode = 0;
        w.edKeyLock = 0;
        w.edFishState = 0;
        w.edFishMsgCount = 0;
    }

    // void EdViewModeOff(): the view mode off (edViewMode).
    DC_ROUTINE(0x169d80, "EdViewModeOff__Fv", leaf, none) { world().edViewMode = 0; }

    // int EdCheckViewMode(): the view mode (edViewMode).
    DC_ROUTINE(0x16a120, "EdCheckViewMode__Fv", leaf, v0)
    {
        call.ctx->r[2].ud[0] = sx(static_cast<uint32_t>(world().edViewMode));
    }

    // void EdMoveVillager(VILLAGER_INFO *): the town's villagers moved (their sequences, collisions and events).
    DC_ROUTINE(0x186ef0, "EdMoveVillager__FP13VILLAGER_INFO", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x186f94: goto L186f94;
        case 0x186fa4: goto L186fa4;
        case 0x186fec: goto L186fec;
        case 0x187028: goto L187028;
        case 0x187038: goto L187038;
        case 0x187058: goto L187058;
        case 0x187068: goto L187068;
        case 0x187090: goto L187090;
        case 0x1870a8: goto L1870a8;
        case 0x1870c8: goto L1870c8;
        case 0x1870e4: goto L1870e4;
        case 0x1870f4: goto L1870f4;
        case 0x187170: goto L187170;
        case 0x186f44: goto L186f44;
        case 0x1871a0: goto L1871a0;
        case 0x1871ac: goto L1871ac;
        case 0x187260: goto L187260;
        case 0x18726c: goto L18726c;
        case 0x18727c: goto L18727c;
        case 0x1872a4: goto L1872a4;
        case 0x1872c4: goto L1872c4;
        case 0x1872e0: goto L1872e0;
        case 0x1872f0: goto L1872f0;
        case 0x1872fc: goto L1872fc;
        case 0x187314: goto L187314;
        case 0x18732c: goto L18732c;
        case 0x18734c: goto L18734c;
        case 0x187368: goto L187368;
        case 0x1873bc: goto L1873bc;
        case 0x1873e4: goto L1873e4;
        case 0x187430: goto L187430;
        case 0x18744c: goto L18744c;
        case 0x187460: goto L187460;
        case 0x187234: goto L187234;
        default: break;
        }
        call.open(0x1d0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[1].ud[0] = 0x1d20000;
        r[16].ud[0] = sx(world().edExchangeInfo.word0C);
        r[1].ud[0] = 0x1d20000;
        r[18].ud[0] = sx(world().edExchangeInfo.chara);
        r[1].ud[0] = 0x1d20000;
        r[23].ud[0] = sx(world().edExchangeInfo.word18);
        r[17] = {};
        goto L187174;
        for (;;)
        {
        L186f44:
            r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
            r[19].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[20].ud[0] = sx(0x1d27004u + r[19].uw[0]);
            DC_MEMBER(CNPCharacter, shown, call.ram, r[20].uw[0]) = 0;
            r[21].ud[0] = sx(r[22].uw[0] + (((r[17].uw[0] << 3) + r[17].uw[0]) << 4));
            r[2].ud[0] = sx(DC_FIELD(VillagerInfo, placed, call.ram, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[21].uw[0] + 0x70);
                if (call.callGuest(8, 0x121830, 0x186f94)) // sceVu0CopyVector
                    return;
            L186f94:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(r[21].uw[0] + 0x80);
                if (call.callGuest(8, 0x121830, 0x186fa4)) // sceVu0CopyVector
                    return;
            L186fa4:
                r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[21].uw[0]));
                if (sd(r[5].ud[0]) >= 0)
                {
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = sx(0x1d27000u + r[19].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, homeReady, call.ram, r[2].uw[0]));
                    if (r[2].ud[0] == 0)
                        goto L187170;
                }
                if (sd(r[5].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(VillagerInfo, walks, call.ram, r[21].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d19bf0;
                        if (call.callGuest(8, 0x199fd0, 0x186fec)) // CEditPartsInfo::GetPartsInfo
                            return;
                    L186fec:
                        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, inUse, call.ram, r[2].uw[0]));
                        if (r[3].ud[0] == 0)
                            goto L187170;
                        r[3].ud[0] = sx(DC_FIELD(VillagerInfo, partsEntry, call.ram, r[21].uw[0]) << 5);
                        r[2].ud[0] = sx(word(call, (r[3].uw[0] + r[2].uw[0]) + 0x2c));
                        if (r[2].ud[0] == 0)
                            goto L187170;
                        r[2].ud[0] = 1;
                        DC_MEMBER(CNPCharacter, shown, call.ram, r[20].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xa0);
                        r[5].ud[0] = sx(r[21].uw[0] + 0x70);
                        if (call.callGuest(8, 0x121830, 0x187028)) // sceVu0CopyVector
                            return;
                    L187028:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5].ud[0] = sx(r[21].uw[0] + 0x80);
                        if (call.callGuest(8, 0x121830, 0x187038)) // sceVu0CopyVector
                            return;
                    L187038:
                        goto L187068;
                    }
                }
                r[2].ud[0] = 1;
                DC_MEMBER(CNPCharacter, shown, call.ram, r[20].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[21].uw[0] + 0x70);
                if (call.callGuest(8, 0x121830, 0x187058)) // sceVu0CopyVector
                    return;
            L187058:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(r[21].uw[0] + 0x80);
                if (call.callGuest(8, 0x121830, 0x187068)) // sceVu0CopyVector
                    return;
            L187068:
                r[2].ud[0] = sx(DC_FIELD(VillagerInfo, walks, call.ram, r[21].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1d20000;
                    r[2].ud[0] = 0x1d25b90;
                    r[19].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x1390e0, 0x187090)) // CCharacter::SetPosition
                        return;
                L187090:
                    r[4] = r[19];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8);
                    if (call.callGuest(8, 0x139150, 0x1870a8)) // CCharacter::SetRotation
                        return;
                L1870a8:
                    goto L187170;
                }
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[18].uw[0] + 0xa0) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1870c8))
                    return;
            L1870c8:
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = 0x1d25b90;
                r[20].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1870e4)) // sceVu0CopyVector
                    return;
            L1870e4:
                r[4].ud[0] = sx(call.sp() + 0xc0);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x123590, 0x1870f4)) // DistVector
                    return;
            L1870f4:
                r[3].ud[0] = 1;
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = sx(0x1d26d40u + r[19].uw[0]);
                DC_MEMBER(CNPCharacter, seqOn, call.ram, r[4].uw[0]) = r[3].uw[0];
                r[2].ud[0] = 0x41a00000;
                f[1] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L18715c;
                }
                DC_MEMBER(CNPCharacter, seqOn, call.ram, r[4].uw[0]) = 0;
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d267f8u + r[19].uw[0]);
                DC_MEMBER(CNPCharacter, motionNo, call.ram, r[2].uw[0]) = 0;
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d267f4u + r[19].uw[0]);
                DC_MEMBER(CNPCharacter, motionFlags, call.ram, r[2].uw[0]) = 0;
                r[3].ud[0] = 0xffffffffbf800000ull;
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d267f0u + r[19].uw[0]);
                DC_MEMBER(CNPCharacter, motionOverride, call.ram, r[2].uw[0]) = r[3].uw[0];
            L18715c:
                r[4] = r[20];
                r[5] = r[21];
                r[6] = r[16];
                if (call.callGuest(8, 0x187710, 0x187170)) // EdSetVillagerNextPos
                    return;
            }
        L187170:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187174:
            r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x186f44))
                return;
        }
        r[4] = r[23];
        r[5] = r[18];
        r[2].ud[0] = 0x1d20000;
        r[6].ud[0] = 0x1d25b90;
        r[7].ud[0] = sx(call.sp() + 0xe0);
        r[8].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x186cf0, 0x1871a0)) // GetNearVill
            return;
    L1871a0:
        r[6] = {};
        goto L18721c;
        for (;;)
        {
        L1871ac:
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + call.sp());
            f[1] = word(call, r[4].uw[0] + 0x110);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187228;
            }
            r[3].ud[0] = 0x43160000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187218;
            }
            r[5].ud[0] = 1;
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0xe0));
            r[4].ud[0] = sx((r[4].uw[0] << 5) + r[4].uw[0]);
            r[4].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 5);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d27004u + r[4].uw[0]);
            DC_MEMBER(CNPCharacter, shown, call.ram, r[3].uw[0]) = r[5].uw[0];
        L187218:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L18721c:
            r[3].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1871ac))
                return;
        }
    L187228:
        r[17] = {};
        goto L187464;
        for (;;)
        {
        L187234:
            r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
            r[18].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[19].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[4] = r[19];
            if (call.callGuest(8, 0x155fb0, 0x187260)) // CNPCharacter::Step
                return;
        L187260:
            r[4] = r[19];
            if (call.callGuest(8, 0x1560f0, 0x18726c)) // CNPCharacter::ShadowStep
                return;
        L18726c:
            r[4] = r[19];
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x18727c)) // CCharacter::ClothStep
                return;
        L18727c:
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d2700cu + r[18].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(CNPCharacter, talkVariants, call.ram, r[3].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x140);
                r[5].ud[0] = sx(r[19].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1872a4)) // sceVu0CopyVector
                    return;
            L1872a4:
                r[21].ud[0] = sx(call.sp() + 0x144);
                r[20].ud[0] = sx(call.sp() + 0x148);
                r[4] = r[16];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
                f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                if (call.callGuest(8, 0x1a1760, 0x1872c4)) // CEditGround::GetAlt
                    return;
            L1872c4:
                f[20] = f[0];
                r[4] = r[19];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
                f[13] = f[20];
                f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                if (call.callGuest(8, 0x138fb0, 0x1872e0)) // CCharacter::SetPosition
                    return;
            L1872e0:
                r[4] = r[19];
                r[5] = {};
                if (call.callGuest(8, 0x138220, 0x1872f0)) // CCharacter::FootSoundEnable
                    return;
            L1872f0:
                r[4] = r[19];
                if (call.callGuest(8, 0x156670, 0x1872fc)) // CNPCharacter::CheckDraw
                    return;
            L1872fc:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x138220, 0x187314)) // CCharacter::FootSoundEnable
                        return;
                L187314:
                    r[2].ud[0] = sx(world().workBuffer);
                    DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                    r[4].ud[0] = sx(world().workBuffer);
                    r[5].ud[0] = 0x7d0;
                    if (call.callGuest(8, 0x1278a0, 0x18732c)) // CDataAlloc2_1_::Alloc
                        return;
                L18732c:
                    r[22] = r[2];
                    r[4] = r[16];
                    r[5] = r[22];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
                    f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                    f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                    if (call.callGuest(8, 0x1a5170, 0x18734c)) // CEditGround::PickUpEditAreaPoly
                        return;
                L18734c:
                    r[18] = r[2];
                    r[4] = r[16];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
                    f[13] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                    f[14] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                    if (call.callGuest(8, 0x1a1960, 0x187368)) // CEditGround::GetParts
                        return;
                L187368:
                    if (r[2].ud[0] != 0)
                    {
                        f[1] = 0x41a00000;
                        f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140);
                        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x160) = bozo::fadd(call.ctx, f[1], f[2]);
                        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x170) = bozo::fsub(call.ctx, f[2], f[1]);
                        f[2] = DC_MEMBER(FVector, z, call.ram, r[20].uw[0]);
                        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x168) = bozo::fadd(call.ctx, f[1], f[2]);
                        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x178) = f[0];
                        DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x164) = 0x447a0000;
                        r[3].ud[0] = 0xffffffffc47a0000ull;
                        DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x174) = r[3].uw[0];
                        r[4] = r[2];
                        if (call.callGuest(8, 0x1574f0, 0x1873bc)) // CMapObject::GetCollisionFrame
                            return;
                    L1873bc:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 4);
                            r[5].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                            r[4] = r[2];
                            r[6].ud[0] = sx(call.sp() + 0x160);
                            if (call.callGuest(8, 0x12a390, 0x1873e4)) // C::PickUpNearPoly
                                return;
                        L1873e4:
                            r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        }
                    }
                    if (sd(r[18].ud[0]) > 0)
                    {
                        f[1] = DC_MEMBER(FVector, y, call.ram, r[21].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[1], 0x41f00000u);
                        DC_MEMBER(FVector, y, call.ram, r[21].uw[0]) = f[0];
                        r[2].ud[0] = 0x447a0000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x140);
                        r[5].ud[0] = sx(call.sp() + 0x180);
                        r[6].ud[0] = sx(call.sp() + 0x150);
                        r[7] = r[22];
                        r[8] = r[18];
                        r[9] = {};
                        if (call.callGuest(8, 0x14abb0, 0x187430)) // GetFootPoly
                            return;
                    L187430:
                        if (r[2].ud[0] != 0)
                        {
                            f[20] = word(call, call.sp() + 0x154);
                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x1c2)));
                            r[4] = r[19];
                            if (call.callGuest(8, 0x138210, 0x18744c)) // CCharacter::SetFootSoundID
                                return;
                        }
                    }
                L18744c:
                    DC_MEMBER(FVector, y, call.ram, r[21].uw[0]) = f[20];
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x1390e0, 0x187460)) // CCharacter::SetPosition
                        return;
                }
            }
        L187460:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187464:
            r[3].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x187234))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x186ef0, 0x186f94, 0x186fa4, 0x186fec, 0x187028, 0x187038, 0x187058, 0x187068, 0x187090, 0x1870a8,
               0x1870c8, 0x1870e4, 0x1870f4, 0x187170, 0x186f44, 0x1871a0, 0x1871ac, 0x187260, 0x18726c, 0x18727c,
               0x1872a4, 0x1872c4, 0x1872e0, 0x1872f0, 0x1872fc, 0x187314, 0x18732c, 0x18734c, 0x187368, 0x1873bc,
               0x1873e4, 0x187430, 0x18744c, 0x187460, 0x187234);

    // void EdDrawCharacter(CCharacter *, int, int, CNPCharacter *, int *, int, ED_EVENT_POINT *, int): the town's
    // characters drawn.
    DC_ROUTINE(0x1725f0, "EdDrawCharacter__FP10CCharacteriiP12CNPCharacterPiiP13ED_EVENT_INFO", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1726a0: goto L1726a0;
        case 0x172734: goto L172734;
        case 0x1727bc: goto L1727bc;
        case 0x1727d0: goto L1727d0;
        case 0x1727e4: goto L1727e4;
        case 0x172708: goto L172708;
        case 0x172814: goto L172814;
        case 0x172824: goto L172824;
        case 0x172834: goto L172834;
        case 0x172848: goto L172848;
        case 0x172858: goto L172858;
        case 0x172870: goto L172870;
        case 0x17288c: goto L17288c;
        case 0x172898: goto L172898;
        case 0x1728b8: goto L1728b8;
        case 0x172934: goto L172934;
        case 0x1728c4: goto L1728c4;
        case 0x172958: goto L172958;
        case 0x172968: goto L172968;
        case 0x17298c: goto L17298c;
        case 0x17299c: goto L17299c;
        case 0x1729b0: goto L1729b0;
        case 0x1729e0: goto L1729e0;
        case 0x172a48: goto L172a48;
        case 0x172a58: goto L172a58;
        case 0x172a6c: goto L172a6c;
        case 0x1729bc: goto L1729bc;
        default: break;
        }
        call.open(0x1d0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[23] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[18] = r[9];
        r[17] = r[10];
        r[3].ud[0] = sx(gpWord(call, -0x70b8));
        if (r[3].ud[0] != 0)
        {
            r[21] = {};
        }
        if (r[17].ud[0] != 0)
        {
            r[18] = {};
            r[21].ud[0] = 3;
            r[3].ud[0] = sx(DC_FIELD(EdEventInfo, npcDraw, call.ram, r[17].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(0xfffffffe);
                r[21].ud[0] = r[21].ud[0] & r[3].ud[0];
            }
            r[3].ud[0] = sx(DC_FIELD(EdEventInfo, npcDrawShadow, call.ram, r[17].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(0xfffffffd);
                r[21].ud[0] = r[21].ud[0] & r[3].ud[0];
            }
            else
            {
                r[18].ud[0] = r[18].ud[0] | 0x1;
            }
            if (r[19].ud[0] != 0)
            {
                r[16] = {};
                goto L1726f0;
                for (;;)
                {
                L1726a0:
                    r[4].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(DC_ELEMENT(EdEventInfo, npcDrawOf, call.ram, (r[4].uw[0] + r[17].uw[0]) + 0xb4));
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                        word(call, r[3].uw[0]) = 0;
                    }
                    r[3].ud[0] = sx(DC_ELEMENT(EdEventInfo, npcDrawShadowOf, call.ram, (r[4].uw[0] + r[17].uw[0]) + 0xf4));
                    if (r[3].ud[0] == 0)
                    {
                        r[5].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(word(call, r[5].uw[0]));
                        r[3].ud[0] = r[4].ud[0] & sx(0xfffffffd);
                        word(call, r[5].uw[0]) = r[3].uw[0];
                    }
                    else
                    {
                        r[18].ud[0] = r[18].ud[0] | 0x1;
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1726f0:
                    r[3].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1726a0))
                        return;
                }
            }
            r[16] = {};
            goto L1727e8;
        L172708:
            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
            DC_MEMBER(EdDrawCharacterFrame, villagerOffset, call.ram, call.sp() + 0xb0) = (r[3].uw[0] + (r[3].uw[0] << 2)) << 5;
            r[2].ud[0] = sx(DC_MEMBER(EdDrawCharacterFrame, villagerOffset, call.ram, call.sp() + 0xb0));
            r[30].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            r[4] = r[30];
            if (call.callGuest(8, 0x156670, 0x172734)) // CNPCharacter::CheckDraw
                return;
        L172734:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = sx(DC_ELEMENT(EdEventInfo, npcDrawBefore, call.ram, (r[4].uw[0] + r[17].uw[0]) + 0x1b4));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(word(call, r[5].uw[0])) & 0x1;
                    if (r[3].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_MEMBER(EdDrawCharacterFrame, villagerOffset, call.ram, call.sp() + 0xb0) + r[20].uw[0]);
                        r[3].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, on, call.ram, r[4].uw[0])) ? 1 : 0;
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, homeReady, call.ram, r[4].uw[0])) ? 1 : 0;
                        }
                        r[3].ud[0] = r[3].ud[0] & 0xff;
                        if (r[3].ud[0] != 0)
                        {
                            word(call, r[5].uw[0]) = 0;
                            r[3].ud[0] = sx(DC_MEMBER(EdDrawCharacterFrame, villagerOffset, call.ram, call.sp() + 0xb0) + r[20].uw[0]);
                            DC_MEMBER(EdDrawCharacterFrame, textureGroupAt, call.ram, call.sp() + 0xc0) = r[3].uw[0] + 0x148c;
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = 0;
                            r[6].ud[0] = sx(DC_FIELD(CNPCharacter, textureGroup, call.ram, r[3].uw[0]));
                            if (call.callGuest(8, 0x133070, 0x1727bc)) // CTextureManager::ReloadTexture
                                return;
                        L1727bc:
                            r[4] = r[30];
                            r[2].ud[0] = sx(DC_MEMBER(EdDrawCharacterFrame, textureGroupAt, call.ram, call.sp() + 0xc0));
                            r[5].ud[0] = sx(DC_MEMBER(CNPCharacter, textureGroup, call.ram, r[2].uw[0]));
                            if (call.callGuest(8, 0x138050, 0x1727d0)) // CCharacter::TextureAnime
                                return;
                        L1727d0:
                            r[4] = r[30];
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[30].uw[0]) + 0xac));
                            if (call.callGuest(8, r[25].uw[0], 0x1727e4))
                                return;
                        }
                    }
                }
            }
        L1727e4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1727e8:
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (r[19].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x172708))
                        return;
                    goto L172708;
                }
            }
        }
        if (r[18].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x12dcb0, 0x172814)) // MGGetPLight
                return;
        L172814:
            r[4].ud[0] = sx(call.sp() + 0x110);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121840, 0x172824)) // sceVu0CopyMatrix
                return;
        L172824:
            r[4].ud[0] = sx(call.sp() + 0x190);
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x121840, 0x172834)) // sceVu0CopyMatrix
                return;
        L172834:
            r[2].ud[0] = 0x40400000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x110);
            if (call.callGuest(8, 0x187f50, 0x172848)) // EdLimitShadowLight
                return;
        L172848:
            r[4].ud[0] = sx(call.sp() + 0x110);
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x12dc20, 0x172858)) // MGSetPLight
                return;
        L172858:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 0x16;
            if (call.callGuest(8, 0x133070, 0x172870)) // CTextureManager::ReloadTexture
                return;
        L172870:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a2a0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x17288c)) // CTextureManager::GetTexture
                return;
        L17288c:
            r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
            if (call.callGuest(8, 0x1308a0, 0x172898)) // MGBeginDrawShadow
                return;
        L172898:
            r[2].ud[0] = r[21].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[4] = r[22];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, drawShadow, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[22].uw[0]) + 0xb0));
                if (call.callGuest(8, r[25].uw[0], 0x1728b8))
                    return;
            }
        L1728b8:
            r[16] = {};
            goto L172938;
        L1728c4:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + (r[16].uw[0] << 2))) & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[4] = {};
                r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                r[5].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                r[3].ud[0] = sx(r[5].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CNPCharacter, on, call.ram, r[3].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CNPCharacter, homeReady, call.ram, r[3].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 0 + 0x1;
                    }
                }
                r[2].ud[0] = r[4].ud[0] & 0xff;
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[20].uw[0] + r[5].uw[0]);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, drawShadow, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[4].uw[0]) + 0xb0));
                    if (call.callGuest(8, r[25].uw[0], 0x172934))
                        return;
                }
            }
        L172934:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L172938:
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (r[19].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1728c4))
                        return;
                    goto L1728c4;
                }
            }
            r[4].ud[0] = 0x34;
            if (call.callGuest(8, 0x130b30, 0x172958)) // MGEndDrawShadow
                return;
        L172958:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x12dc20, 0x172968)) // MGSetPLight
                return;
        }
    L172968:
        r[3].ud[0] = r[21].ud[0] & 0x1;
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 8;
            if (call.callGuest(8, 0x133070, 0x17298c)) // CTextureManager::ReloadTexture
                return;
        L17298c:
            r[4] = r[22];
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x138050, 0x17299c)) // CCharacter::TextureAnime
                return;
        L17299c:
            r[4] = r[22];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[22].uw[0]) + 0xac));
            if (call.callGuest(8, r[25].uw[0], 0x1729b0))
                return;
        }
    L1729b0:
        r[16] = {};
        goto L172a70;
    L1729bc:
        r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + (r[3].uw[0] << 2));
        r[17].ud[0] = sx(r[2].uw[0] << 5);
        r[18].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x156670, 0x1729e0)) // CNPCharacter::CheckDraw
            return;
    L1729e0:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[19].uw[0] + (r[16].uw[0] << 2))) & 0x1;
            if (r[3].ud[0] != 0)
            {
                r[4] = r[18];
                r[3].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, on, call.ram, r[4].uw[0])) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, homeReady, call.ram, r[4].uw[0])) ? 1 : 0;
                }
                r[3].ud[0] = r[3].ud[0] & 0xff;
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                    r[17].ud[0] = sx(r[3].uw[0] + 0x148c);
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    r[6].ud[0] = sx(DC_FIELD(CNPCharacter, textureGroup, call.ram, r[3].uw[0]));
                    if (call.callGuest(8, 0x133070, 0x172a48)) // CTextureManager::ReloadTexture
                        return;
                L172a48:
                    r[4] = r[18];
                    r[5].ud[0] = sx(DC_MEMBER(CNPCharacter, textureGroup, call.ram, r[17].uw[0]));
                    if (call.callGuest(8, 0x138050, 0x172a58)) // CCharacter::TextureAnime
                        return;
                L172a58:
                    r[4] = r[18];
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0xac));
                    if (call.callGuest(8, r[25].uw[0], 0x172a6c))
                        return;
                }
            }
        }
    L172a6c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L172a70:
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (r[19].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1729bc))
                    return;
                goto L1729bc;
            }
        }
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x1725f0, 0x1726a0, 0x172734, 0x1727bc, 0x1727d0, 0x1727e4, 0x172708, 0x172814, 0x172824, 0x172834,
               0x172848, 0x172858, 0x172870, 0x17288c, 0x172898, 0x1728b8, 0x172934, 0x1728c4, 0x172958, 0x172968,
               0x17298c, 0x17299c, 0x1729b0, 0x1729e0, 0x172a48, 0x172a58, 0x172a6c, 0x1729bc);

    // int EdSearchNearNPC(CCharacter *, CNPCharacter *, int): the villager nearest the player (to talk to).
    DC_ROUTINE(0x198cc0, "EdSearchNearNPC__FP10CCharacterP12CNPCharacteri", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x198d20: goto L198d20;
        case 0x198d98: goto L198d98;
        case 0x198db4: goto L198db4;
        case 0x198e18: goto L198e18;
        case 0x198e60: goto L198e60;
        case 0x198e74: goto L198e74;
        case 0x198e88: goto L198e88;
        case 0x198e98: goto L198e98;
        case 0x198eb4: goto L198eb4;
        case 0x198ee8: goto L198ee8;
        case 0x198d2c: goto L198d2c;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[23] = r[6];
        r[17].ud[0] = sx(0xffffffff);
        f[20] = 0;
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]) + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x198d20))
            return;
    L198d20:
        r[16] = {};
        goto L198f3c;
        for (;;)
        {
        L198d2c:
            r[3].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
            r[18].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[3].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
            r[22].ud[0] = sx(r[3].uw[0] + 0x1444);
            r[2].ud[0] = sx(DC_FIELD(CNPCharacter, talkInfo, call.ram, r[3].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, on, call.ram, r[3].uw[0])) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, homeReady, call.ram, r[3].uw[0])) ? 1 : 0;
                }
                r[2].ud[0] = r[2].ud[0] & 0xff;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                    DC_FIELD(CNPCharacter, word1468, call.ram, r[2].uw[0]) = 0;
                    r[4] = r[21];
                    r[5].ud[0] = sx(call.sp() + 0xe0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]) + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x198d98))
                        return;
                L198d98:
                    r[19].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0xf0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[19].uw[0]) + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x198db4))
                        return;
                L198db4:
                    r[3].ud[0] = sx(call.sp() + 0xe4);
                    r[2].ud[0] = sx(call.sp() + 0xf4);
                    f[1] = bozo::fsub(call.ctx, word(call, r[3].uw[0]), word(call, r[2].uw[0]));
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L198dec;
                    }
                    f[1] = f[1] ^ 0x80000000;
                L198dec:
                    f[0] = DC_FIELD(CCharacter, shopTalkScale, call.ram, r[21].uw[0]);
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L198f38;
                    }
                    word(call, r[2].uw[0]) = 0;
                    word(call, r[3].uw[0]) = 0;
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5].ud[0] = sx(call.sp() + 0xf0);
                    if (call.callGuest(8, 0x123590, 0x198e18)) // DistVector
                        return;
                L198e18:
                    f[21] = f[0];
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7da8), DC_MEMBER(CNPCharacter, wordB0, call.ram, (r[18].uw[0] + r[20].uw[0]) + 0xb0));
                    r[2].ud[0] = 0x40a00000;
                    f[0] = bozo::fadd(call.ctx, r[2].uw[0], f[1]);
                    {
                        const bool c = bozo::ps2f::le(f[21], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L198f38;
                    }
                    r[4] = r[21];
                    r[5] = r[19];
                    r[6].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x156c10, 0x198e60)) // CObject::GetDir
                        return;
                L198e60:
                    r[30].ud[0] = sx(call.sp() + 0xb8);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
                    f[13] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
                    if (call.callGuest(8, 0x11dd40, 0x198e74)) // atan2f
                        return;
                L198e74:
                    r[4] = r[19];
                    r[5] = r[21];
                    r[6].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x156c10, 0x198e88)) // CObject::GetDir
                        return;
                L198e88:
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
                    f[13] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
                    if (call.callGuest(8, 0x11dd40, 0x198e98)) // atan2f
                        return;
                L198e98:
                    f[22] = f[0];
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[19].uw[0]) + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x198eb4))
                        return;
                L198eb4:
                    r[1].ud[0] = 0x1d40000;
                    r[4].ud[0] = sx(edEventInfo(call.ram).villagerInfo);
                    r[3].ud[0] = sx(DC_MEMBER(CNPCharacter, talkInfo, call.ram, r[22].uw[0]));
                    r[2].ud[0] = sx((((r[3].uw[0] << 3) + r[3].uw[0]) << 4) + r[4].uw[0]);
                    r[19].ud[0] = sx(word(call, r[2].uw[0] + 0x6c));
                    f[12] = f[22];
                    f[13] = word(call, call.sp() + 0xd4);
                    f[14] = gpWord(call, -0x7da4);
                    if (call.callGuest(8, 0x123b30, 0x198ee8)) // AngleCmp
                        return;
                L198ee8:
                    if (r[2].ud[0] != 0)
                    {
                        if (r[19].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, talkVariants, call.ram, (r[18].uw[0] + r[20].uw[0]) + 0x147c));
                            if (r[2].ud[0] == 0)
                                goto L198f38;
                        }
                    }
                    if (sd(r[17].ud[0]) < 0)
                    {
                        f[20] = f[21];
                        r[17] = r[16];
                        goto L198f38;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[21], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L198f38;
                    }
                    f[20] = f[21];
                    r[17] = r[16];
                }
            }
        L198f38:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L198f3c:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x198d2c))
                return;
        }
        r[2] = r[17];
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_RESUMES(0x198cc0, 0x198d20, 0x198d98, 0x198db4, 0x198e18, 0x198e60, 0x198e74, 0x198e88, 0x198e98, 0x198eb4,
               0x198ee8, 0x198d2c);

    // int GetNearVill(CCamera *, CCharacter *, CNPCharacter *, int *, float *): the villager nearest the camera's view.
    DC_ROUTINE(0x186cf0, "GetNearVill__FP7CCameraP10CCharacterP12CNPCharacterPiPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x186d34: goto L186d34;
        case 0x186d44: goto L186d44;
        case 0x186d54: goto L186d54;
        case 0x186db8: goto L186db8;
        case 0x186dcc: goto L186dcc;
        case 0x186ddc: goto L186ddc;
        case 0x186e04: goto L186e04;
        case 0x186d60: goto L186d60;
        case 0x186e30: goto L186e30;
        case 0x186e24: goto L186e24;
        default: break;
        }
        call.open(0xb0, saves);
        r[16] = r[4];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x186d34))
            return;
    L186d34:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1243a0, 0x186d44)) // CCamera::GetDir
            return;
    L186d44:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x124670, 0x186d54)) // CCamera::GetPos
            return;
    L186d54:
        r[16] = {};
        goto L186e0c;
        for (;;)
        {
        L186d60:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            word(call, r[19].uw[0] + r[4].uw[0]) = r[16].uw[0];
            r[3].ud[0] = 0xffffffffbf800000ull;
            r[17].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
            word(call, r[17].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
            r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 5) + r[20].uw[0]);
            r[5].ud[0] = sx(r[4].uw[0] + 0x1474);
            r[3].ud[0] = sx(DC_FIELD(CNPCharacter, shown, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(CNPCharacter, shown, call.ram, r[5].uw[0]) = 0;
                r[5].ud[0] = sx(call.sp() + 0xa0);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x186db8))
                    return;
            L186db8:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                r[6].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x1217b8, 0x186dcc)) // sceVu0SubVector
                    return;
            L186dcc:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x121620, 0x186ddc)) // sceVu0InnerProduct
                    return;
            L186ddc:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L186e08;
                }
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x123590, 0x186e04)) // DistVector
                    return;
            L186e04:
                word(call, r[17].uw[0]) = f[0];
            }
        L186e08:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L186e0c:
            r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x186d60))
                return;
        }
        r[16] = {};
        goto L186ebc;
        for (;;)
        {
        L186e24:
            r[4].ud[0] = sx(r[16].uw[0] + 0x1);
            goto L186eac;
            for (;;)
            {
            L186e30:
                r[6].ud[0] = sx(r[4].uw[0] << 2);
                r[9].ud[0] = sx(r[18].uw[0] + r[6].uw[0]);
                f[1] = word(call, r[9].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L186ea8;
                }
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[8].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                f[2] = word(call, r[8].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[2], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L186e80;
                }
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L186ea8;
                }
            L186e80:
                r[7].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[5].ud[0] = sx(word(call, r[7].uw[0]));
                r[6].ud[0] = sx(r[19].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                word(call, r[7].uw[0]) = r[3].uw[0];
                word(call, r[6].uw[0]) = r[5].uw[0];
                f[1] = word(call, r[8].uw[0]);
                f[0] = word(call, r[9].uw[0]);
                word(call, r[8].uw[0]) = f[0];
                word(call, r[9].uw[0]) = f[1];
            L186ea8:
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L186eac:
                r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x186e30))
                    return;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L186ebc:
            r[3].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x186e24))
                return;
        }
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x186cf0, 0x186d34, 0x186d44, 0x186d54, 0x186db8, 0x186dcc, 0x186ddc, 0x186e04, 0x186d60, 0x186e30,
               0x186e24);

    // int EdEventNPCStep(): the villagers' frame during an event.
    DC_ROUTINE(0x1987d0, "EdEventNPCStep__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x198820: goto L198820;
        case 0x198838: goto L198838;
        case 0x198850: goto L198850;
        case 0x1988c8: goto L1988c8;
        case 0x1988e4: goto L1988e4;
        case 0x19885c: goto L19885c;
        case 0x198928: goto L198928;
        case 0x198994: goto L198994;
        case 0x198934: goto L198934;
        default: break;
        }
        call.open(0x50, saves);
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[16].ud[0] = sx(DC_FIELD(CCharacter, clothWind, call.ram, r[4].uw[0]));
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).npcStop);
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x40) = 0;
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x44) = 0;
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x48) = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setVelocity, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x1c));
            if (call.callGuest(8, r[25].uw[0], 0x198820))
                return;
        L198820:
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x8));
            if (call.callGuest(8, r[25].uw[0], 0x198838))
                return;
        L198838:
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x90));
            if (call.callGuest(8, r[25].uw[0], 0x198850))
                return;
        }
    L198850:
        r[17] = {};
        goto L1988e8;
        for (;;)
        {
        L19885c:
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
            r[18].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            word(call, (r[18].uw[0] + r[4].uw[0]) + 0xc98) = r[16].uw[0];
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d344u + r[3].uw[0]);
            r[2].ud[0] = sx(DC_ELEMENT(EdEventInfo, npcStopOf, call.ram, r[2].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1d40000;
                word(call, (edEventInfo(call.ram).villagers + r[18].uw[0]) + 0x11b0) = 0;
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x1988c8))
                    return;
            L1988c8:
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x90));
                if (call.callGuest(8, r[25].uw[0], 0x1988e4))
                    return;
            }
        L1988e4:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1988e8:
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(edEventInfo(call.ram).villagerCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x19885c))
                return;
        }
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).npcStop);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[5] = {};
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x94));
            if (call.callGuest(8, r[25].uw[0], 0x198928))
                return;
        }
    L198928:
        r[17] = {};
        goto L198998;
        for (;;)
        {
        L198934:
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
            r[5].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            word(call, (r[5].uw[0] + r[4].uw[0]) + 0xc98) = r[16].uw[0];
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d344u + r[3].uw[0]);
            r[2].ud[0] = sx(DC_ELEMENT(EdEventInfo, npcStopOf, call.ram, r[2].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[5] = {};
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0x94));
                if (call.callGuest(8, r[25].uw[0], 0x198994))
                    return;
            }
        L198994:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L198998:
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(edEventInfo(call.ram).villagerCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x198934))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1987d0, 0x198820, 0x198838, 0x198850, 0x1988c8, 0x1988e4, 0x19885c, 0x198928, 0x198994, 0x198934);

    // EdMoveVillagerSubMap(VILLAGER_INFO *): it calls CCharacter::SetPosition, CCharacter::SetRotation, GetNearVill,
    // CNPCharacter::Step, CNPCharacter::ShadowStep, CCharacter::ClothStep.
    DC_ROUTINE(0x1874b0, "EdMoveVillagerSubMap__FP13VILLAGER_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x187560: goto L187560;
        case 0x187570: goto L187570;
        case 0x1874f8: goto L1874f8;
        case 0x1875c0: goto L1875c0;
        case 0x1875cc: goto L1875cc;
        case 0x1876ac: goto L1876ac;
        case 0x1876b8: goto L1876b8;
        case 0x1876c8: goto L1876c8;
        case 0x187654: goto L187654;
        default: break;
        }
        call.open(0xf0, saves);
        r[22] = r[4];
        r[1].ud[0] = 0x1d20000;
        r[23].ud[0] = sx(world().edExchangeInfo.chara);
        r[1].ud[0] = 0x1d20000;
        r[16].ud[0] = sx(world().edExchangeInfo.word18);
        r[17] = {};
        goto L187594;
        for (;;)
        {
        L1874f8:
            r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
            r[18].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(0x1d26fd4u + r[18].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, talkInfo, call.ram, r[2].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[21].ud[0] = sx(0x1d27004u + r[18].uw[0]);
                DC_MEMBER(CNPCharacter, shown, call.ram, r[21].uw[0]) = 0;
                r[2].ud[0] = 0x1d20000;
                r[20].ud[0] = sx(0x1d25b90u + r[18].uw[0]);
                r[2].ud[0] = sx(((r[17].uw[0] << 3) + r[17].uw[0]) << 4);
                r[19].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[4] = r[20];
                r[5].ud[0] = sx(r[19].uw[0] + 0x70);
                if (call.callGuest(8, 0x1390e0, 0x187560)) // CCharacter::SetPosition
                    return;
            L187560:
                r[4] = r[20];
                r[5].ud[0] = sx(r[19].uw[0] + 0x80);
                if (call.callGuest(8, 0x1391e0, 0x187570)) // CCharacter::SetRotation
                    return;
            L187570:
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d25c4cu + r[18].uw[0]);
                r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, rootFrame, call.ram, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    DC_MEMBER(CNPCharacter, shown, call.ram, r[21].uw[0]) = r[2].uw[0];
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187594:
            r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1874f8))
                return;
        }
        r[4] = r[16];
        r[5] = r[23];
        r[2].ud[0] = 0x1d20000;
        r[6].ud[0] = 0x1d25b90;
        r[7].ud[0] = sx(call.sp() + 0x90);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x186cf0, 0x1875c0)) // GetNearVill
            return;
    L1875c0:
        r[6] = {};
        goto L18763c;
        for (;;)
        {
        L1875cc:
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + call.sp());
            f[1] = word(call, r[4].uw[0] + 0xc0);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187648;
            }
            r[3].ud[0] = 0x43160000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187638;
            }
            r[5].ud[0] = 1;
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x90));
            r[4].ud[0] = sx((r[4].uw[0] << 5) + r[4].uw[0]);
            r[4].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 5);
            r[3].ud[0] = 0x1d20000;
            r[3].ud[0] = sx(0x1d27004u + r[4].uw[0]);
            DC_MEMBER(CNPCharacter, shown, call.ram, r[3].uw[0]) = r[5].uw[0];
        L187638:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L18763c:
            r[3].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1875cc))
                return;
        }
    L187648:
        r[17] = {};
        goto L1876cc;
        for (;;)
        {
        L187654:
            r[3].ud[0] = sx((r[17].uw[0] << 5) + r[17].uw[0]);
            r[4].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(0x1d26fd4u + r[4].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(CNPCharacter, talkInfo, call.ram, r[2].uw[0]));
            if (sd(r[2].ud[0]) < 0)
            {
                r[3].ud[0] = 1;
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d27004u + r[4].uw[0]);
                DC_MEMBER(CNPCharacter, shown, call.ram, r[2].uw[0]) = r[3].uw[0];
            }
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[16].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4] = r[16];
            if (call.callGuest(8, 0x155fb0, 0x1876ac)) // CNPCharacter::Step
                return;
        L1876ac:
            r[4] = r[16];
            if (call.callGuest(8, 0x1560f0, 0x1876b8)) // CNPCharacter::ShadowStep
                return;
        L1876b8:
            r[4] = r[16];
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x1876c8)) // CCharacter::ClothStep
                return;
        L1876c8:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1876cc:
            r[3].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x187654))
                return;
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1874b0, 0x187560, 0x187570, 0x1874f8, 0x1875c0, 0x1875cc, 0x1876ac, 0x1876b8, 0x1876c8, 0x187654);

    // EdInitCameraParam(CCameraFollow *): it calls CCameraFollow::SetDistance, CCameraFollow::SetHeight.
    DC_ROUTINE(0x169f80, "EdInitCameraParam__FP13CCameraFollow", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x169fa4: goto L169fa4;
        case 0x169fb8: goto L169fb8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] != 0)
        {
            f[12] = gpWord(call, -0x78d8);
            if (call.callGuest(8, 0x124b70, 0x169fa4)) // CCamera::SetDistance
                return;
        L169fa4:
            r[2].ud[0] = 0x40a00000;
            f[12] = r[2].uw[0];
            r[4] = r[16];
            if (call.callGuest(8, 0x124bb0, 0x169fb8)) // CCamera::SetHeight
                return;
        }
    L169fb8:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x169f80, 0x169fa4, 0x169fb8);
}
