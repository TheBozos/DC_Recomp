// The game's main loop (main): the mode it runs, the map that picks the next one, its ending flag and statics left
// guest RAM for the native world (world.h: mainMode, mainSubMap, saveMenuMode, main...).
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int main(): the game's loop. Once: mwInit, two statics, the mode 7 (the boot), the pad and the system's set-up.
    // Then for ever: initialize_data the first time (unless mode 12), the reads and the sound stepped, the boot's mode
    // 7 becomes 1 with map 801; the mode's overlay loaded (LoadOverlay), the render info, the map ids cleared for
    // modes 7, 9, 10 and 14; the mode run by its table (0x299430, modes 0..14: the title, the opening, the town, the
    // dungeon, the editor, the menus...), each returning the next map (gp - 0x7960); the map picks the next mode:
    // below 200 the town (2), below 300 the dungeon (3, its floor - 200: mainSubMap), 400 the opening (5), 800 and
    // 801 the title's two modes (0, 1), 1000 the ending (13, saveMenuMode 2); the trial's end (CheckTrialEnd) gives
    // mode 11; then it waits for the reads (ReadBGSync). The mode, the sub-map, the ending flag and the statics left
    // guest RAM for the native world (world.h: main...). It never returns: DC_WAITS (the check runs it as "on").
    DC_ROUTINE(0x1410b0, "main", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1410d8: goto L1410d8;
        case 0x141134: goto L141134;
        case 0x14113c: goto L14113c;
        case 0x141148: goto L141148;
        case 0x141160: goto L141160;
        case 0x1411a0: goto L1411a0;
        case 0x1411b0: goto L1411b0;
        case 0x1411b8: goto L1411b8;
        case 0x1411d0: goto L1411d0;
        case 0x1411e0: goto L1411e0;
        case 0x1411f4: goto L1411f4;
        case 0x141210: goto L141210;
        case 0x14122c: goto L14122c;
        case 0x141248: goto L141248;
        case 0x1411c4: goto L1411c4;
        case 0x14127c: goto L14127c;
        case 0x1412c0: goto L1412c0;
        case 0x1412d0: goto L1412d0;
        case 0x1412d8: goto L1412d8;
        case 0x141304: goto L141304;
        case 0x14132c: goto L14132c;
        case 0x14140c: goto L14140c;
        case 0x14141c: goto L14141c;
        case 0x141468: goto L141468;
        case 0x1414dc: goto L1414dc;
        case 0x141534: goto L141534;
        case 0x1415b0: goto L1415b0;
        case 0x141588: goto L141588;
        case 0x1415b8: goto L1415b8;
        case 0x141548: goto L141548;
        case 0x141448: goto L141448;
        case 0x141568: goto L141568;
        case 0x141578: goto L141578;
        case 0x141558: goto L141558;
        case 0x141458: goto L141458;
        case 0x141450: goto L141450;
        case 0x141460: goto L141460;
        case 0x141470: goto L141470;
        case 0x141478: goto L141478;
        case 0x141490: goto L141490;
        case 0x1414a4: goto L1414a4;
        case 0x1414b4: goto L1414b4;
        case 0x1414d4: goto L1414d4;
        case 0x1414f4: goto L1414f4;
        case 0x1414fc: goto L1414fc;
        case 0x141510: goto L141510;
        case 0x141528: goto L141528;
        case 0x141540: goto L141540;
        case 0x141550: goto L141550;
        case 0x141560: goto L141560;
        case 0x141570: goto L141570;
        case 0x141580: goto L141580;
        case 0x1415a0: goto L1415a0;
        case 0x1415a8: goto L1415a8;
        case 0x1415c8: goto L1415c8;
        case 0x1415c0: goto L1415c0;
        case 0x1415e0: goto L1415e0;
        case 0x141658: goto L141658;
        case 0x141690: goto L141690;
        case 0x1416a4: goto L1416a4;
        case 0x1416bc: goto L1416bc;
        case 0x1416d4: goto L1416d4;
        case 0x14173c: goto L14173c;
        case 0x141930: goto L141930;
        case 0x141984: goto L141984;
        case 0x141adc: goto L141adc;
        case 0x141a80: goto L141a80;
        case 0x141af8: goto L141af8;
        case 0x1419d8: goto L1419d8;
        case 0x141ab8: goto L141ab8;
        case 0x141a2c: goto L141a2c;
        case 0x141a58: goto L141a58;
        case 0x141a10: goto L141a10;
        case 0x1419ec: goto L1419ec;
        case 0x141710: goto L141710;
        case 0x141718: goto L141718;
        case 0x141744: goto L141744;
        case 0x141770: goto L141770;
        case 0x1417a4: goto L1417a4;
        case 0x1417ec: goto L1417ec;
        case 0x14180c: goto L14180c;
        case 0x141828: goto L141828;
        case 0x1417f8: goto L1417f8;
        case 0x141850: goto L141850;
        case 0x14186c: goto L14186c;
        case 0x14187c: goto L14187c;
        case 0x141894: goto L141894;
        case 0x1418b4: goto L1418b4;
        case 0x1418d0: goto L1418d0;
        case 0x1418a0: goto L1418a0;
        case 0x1418e8: goto L1418e8;
        case 0x141904: goto L141904;
        case 0x141928: goto L141928;
        case 0x14194c: goto L14194c;
        case 0x141960: goto L141960;
        case 0x14197c: goto L14197c;
        case 0x14198c: goto L14198c;
        case 0x1419e0: goto L1419e0;
        case 0x1419f4: goto L1419f4;
        case 0x141a34: goto L141a34;
        case 0x141a60: goto L141a60;
        case 0x141a88: goto L141a88;
        case 0x141ab0: goto L141ab0;
        case 0x141ac0: goto L141ac0;
        case 0x141ae4: goto L141ae4;
        case 0x141b08: goto L141b08;
        case 0x141b14: goto L141b14;
        case 0x141b34: goto L141b34;
        case 0x141b44: goto L141b44;
        case 0x141b4c: goto L141b4c;
        case 0x141b60: goto L141b60;
        case 0x141b7c: goto L141b7c;
        case 0x141b98: goto L141b98;
        case 0x141bb4: goto L141bb4;
        case 0x141680: goto L141680;
        case 0x141bc4: goto L141bc4;
        case 0x141bcc: goto L141bcc;
        case 0x141c90: goto L141c90;
        case 0x141cf4: goto L141cf4;
        case 0x141d18: goto L141d18;
        case 0x141d10: goto L141d10;
        case 0x14129c: goto L14129c;
        default: break;
        }
        call.open(0x1f0, saves);
        if (call.callGuest(8, 0x122da0, 0x1410d8)) // mwInit
            return;
    L1410d8:
        r[2].ud[0] = sb(w.mainStatic0Set);
        if (r[2].ud[0] == 0)
        {
            w.mainStatic0 = 0;
            r[2].ud[0] = 1;
            w.mainStatic0Set = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sb(w.mainStatic1Set);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            w.mainStatic1 = r[2].uw[0];
            w.mainStatic1Set = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[16] = {};
        r[17] = {};
        w.mainMode = 7;
        world().mainDungeon = 0;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc440;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2993d8;
        if (call.callGuest(8, 0x105568, 0x141134))
            return;
    L141134:
        if (call.callGuest(8, 0x140b90, 0x14113c))
            return;
        for (;;)
        {
        L14113c:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x141148))
                return;
        L141148:
            if (r[2].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x14113c))
                return;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12a610, 0x141160)) // Init__8CGamePadFv
            return;
    L141160:
        r[2].ud[0] = 0x1cd0000;
        world().saveDataPtr = 0x1cd4140;
        r[2].ud[0] = sx(0xffffffff);
        world().nextMapNo = r[2].uw[0];
        world().mapNo = r[2].uw[0];
        w.mainOldMap = r[2].uw[0];
        world().startEventNo = r[2].uw[0];
        w.saveMenuConfigRead = 0;
        r[2].ud[0] = 0x1cd0000;
        r[4].ud[0] = 0x1cd4140;
        r[5] = {};
        r[2].ud[0] = 0x10000;
        r[6].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x103568, 0x1411a0))
            return;
    L1411a0:
        r[2].ud[0] = 0x1cd0000;
        r[4].ud[0] = 0x1cd4140;
        if (call.callGuest(8, 0x158b60, 0x1411b0)) // Initialize__9CSaveDataFv
            return;
    L1411b0:
        if (call.callGuest(8, 0x238450, 0x1411b8)) // GlobalNameInit__Fv
            return;
    L1411b8:
        r[18] = {};
        goto L14124c;
        for (;;)
        {
        L1411c4:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x1411d0))
                return;
        L1411d0:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12ad70, 0x1411e0))
                return;
        L1411e0:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x12b840, 0x1411f4))
                return;
        L1411f4:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 2;
                if (call.callGuest(8, 0x12b840, 0x141210))
                    return;
            L141210:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 4;
                    if (call.callGuest(8, 0x12b840, 0x14122c))
                        return;
                L14122c:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x12b840, 0x141248))
                            return;
                    }
                }
            }
        L141248:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L14124c:
            r[2].ud[0] = sd(r[18].ud[0]) < 60 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1411c4))
                return;
        }
        world().mapNo = 0xffffffff;
        w.mainMode = 0xa;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x12b5f0, 0x14127c)) // KeyLock2__8CGamePadFi
            return;
    L14127c:
        r[18] = {};
        r[19] = {};
        r[2].ud[0] = sb(w.mainDataInitializedSet);
        if (r[2].ud[0] == 0)
        {
            w.mainDataInitialized = 0;
            r[2].ud[0] = 1;
            w.mainDataInitializedSet = static_cast<uint8_t>(r[2].uw[0]);
        }
    L14129c:
        r[3].ud[0] = sx(w.mainMode);
        r[2].ud[0] = 0xc;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(w.mainDataInitialized);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x141080, 0x1412c0))
                    return;
            L1412c0:
                r[2].ud[0] = 1;
                w.mainDataInitialized = r[2].uw[0];
            }
        }
        if (call.callGuest(8, 0x13ea50, 0x1412d0))
            return;
    L1412d0:
        if (call.callGuest(8, 0x1591a0, 0x1412d8))
            return;
    L1412d8:
        r[3].ud[0] = sx(w.mainMode);
        r[2].ud[0] = 7;
        if (r[3].ud[0] == r[2].ud[0])
        {
            world().mapNo = 0x321;
            r[2].ud[0] = 1;
            w.mainMode = r[2].uw[0];
        }
        r[4].ud[0] = sx(w.mainMode);
        if (call.callGuest(8, 0x140aa0, 0x141304)) // LoadOverlay__Fi
            return;
    L141304:
        f[12] = 0x44480000;
        f[13] = 0x41200000;
        r[2].ud[0] = 0xffff;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        if (call.callGuest(8, 0x12d6e0, 0x14132c)) // MGSetRenderInfo__Ffff
            return;
    L14132c:
        r[4] = {};
        r[5] = {};
        r[3].ud[0] = sx(w.mainMode);
        r[2].ud[0] = 0xe;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xa;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 7;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 9;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L141384;
                    }
                }
            }
        }
        r[2].ud[0] = sx(0xffffffff);
        world().mapNo = r[2].uw[0];
        w.mainOldMap = r[2].uw[0];
    L141384:
        r[4] = {};
        r[4].ud[0] = sx(w.vif1Channel);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x296680;
        r[4] = {};
        r[5] = {};
        r[4] = {};
        r[4].ud[0] = sx(w.vif1Channel);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x24f960;
        r[4] = {};
        r[5] = {};
        r[3].ud[0] = sx(w.mainMode);
        r[2].ud[0] = 0xc;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(world().startEventNo);
            if (sd(r[2].ud[0]) < 0)
            {
                r[4].ud[0] = sx(world().mapNo);
                if (call.callGuest(8, 0x153fc0, 0x14140c))
                    return;
            }
        }
    L14140c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b9c0, 0x14141c)) // StopVibration__8CGamePadFv
            return;
    L14141c:
        r[4].ud[0] = sx(w.mainMode);
        r[1].ud[0] = r[4].ud[0] < 0xf ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1415b0;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x299430;
        r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            switch (target)
            {
            case 0x141468: goto L141468;
            case 0x1414dc: goto L1414dc;
            case 0x141534: goto L141534;
            case 0x1415b0: goto L1415b0;
            case 0x141588: goto L141588;
            case 0x1415b8: goto L1415b8;
            case 0x141548: goto L141548;
            case 0x141448: goto L141448;
            case 0x141568: goto L141568;
            case 0x141578: goto L141578;
            case 0x141558: goto L141558;
            case 0x141458: goto L141458;
            default: break;
            }
            call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
            return;
        }
    L141448:
        if (call.callGuest(8, 0x1dc1420, 0x141450))
            return;
    L141450:
        goto L1415b8;
    L141458:
        if (call.callGuest(8, 0x244b30, 0x141460)) // LangsetInit__Fv
            return;
    L141460:
        goto L1415b8;
    L141468:
        if (call.callGuest(8, 0x140f70, 0x141470)) // LoadSystemMessage__Fv
            return;
    L141470:
        if (call.callGuest(8, 0x238450, 0x141478)) // GlobalNameInit__Fv
            return;
    L141478:
        r[4].ud[0] = 4;
        r[5].ud[0] = 0x1e;
        r[6] = r[4];
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x159200, 0x141490))
            return;
    L141490:
        if (r[18].ud[0] == 0)
        {
            r[18].ud[0] = 1;
            if (call.callGuest(8, 0x223940, 0x1414a4)) // InitExistData__Fv
                return;
        L1414a4:
            r[19] = r[2];
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x1414b4))
                return;
        L1414b4:
            r[2].ud[0] = sx(DC_FIELD(CSaveData, config14, call.ram, r[2].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2] = r[18];
                w.saveMenuConfigRead = r[2].uw[0];
            }
        }
        r[4] = r[19];
        if (call.callGuest(8, 0x1dd1ab0, 0x1414d4))
            return;
    L1414d4:
        goto L1415b8;
    L1414dc:
        r[4].ud[0] = 4;
        r[5].ud[0] = 0x1e;
        r[6] = r[4];
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x159200, 0x1414f4))
            return;
    L1414f4:
        if (call.callGuest(8, 0x1dc8c50, 0x1414fc))
            return;
    L1414fc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x800;
        if (call.callGuest(8, 0x12b810, 0x141510))
            return;
    L141510:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 0x320;
            r[5].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x141d30, 0x141528))
                return;
        L141528:
            r[17].ud[0] = 1;
            goto L1415b8;
        L141534:
            r[4] = {};
            if (call.callGuest(8, 0x178380, 0x141540)) // EditInit__FPv
                return;
        L141540:
            goto L1415b8;
        L141548:
            if (call.callGuest(8, 0x141d40, 0x141550)) // MenuInit__Fv
                return;
        L141550:
            goto L1415b8;
        L141558:
            if (call.callGuest(8, 0x142b00, 0x141560))
                return;
        L141560:
            goto L1415b8;
        L141568:
            if (call.callGuest(8, 0x1427a0, 0x141570))
                return;
        L141570:
            goto L1415b8;
        L141578:
            if (call.callGuest(8, 0x142c50, 0x141580)) // TrialEndInit__Fv
                return;
        L141580:
            goto L1415b8;
        L141588:
            r[4].ud[0] = 4;
            r[5].ud[0] = 0x1e;
            r[6] = r[4];
            r[7].ud[0] = 5;
            if (call.callGuest(8, 0x159200, 0x1415a0))
                return;
        L1415a0:
            if (call.callGuest(8, 0x1daf1c0, 0x1415a8))
                return;
        L1415a8:
            goto L1415b8;
        L1415b0:
            if (call.callGuest(8, 0x1dac1c0, 0x1415b8))
                return;
        }
    L1415b8:
        r[2].ud[0] = sx(0xffffffff);
        world().nextMapNo = r[2].uw[0];
        for (;;)
        {
        L1415c0:
            if (call.callGuest(8, 0x153f40, 0x1415c8))
                return;
        L1415c8:
            if (r[2].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x1415c0))
                return;
        }
        r[2].ud[0] = 0x140000;
        r[4].ud[0] = 0x140f30;
        if (call.callGuest(8, 0x12c700, 0x1415e0)) // MGInitVSyncCallBack__FPFi_i
            return;
    L1415e0:
        r[4] = {};
        r[4].ud[0] = sx(w.vif1Channel);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x296680;
        r[4] = {};
        r[5] = {};
        r[4] = {};
        r[4].ud[0] = sx(w.vif1Channel);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x24f960;
        r[4] = {};
        r[5] = {};
        r[2].ud[0] = 0x83;
        r[1].ud[0] = 0x10000000;
        r[4] = {};
        if (call.callGuest(8, 0x112f00, 0x141658))
            return;
    L141658:
        r[5].ud[0] = sx(w.vif1Channel);
        r[4].ud[0] = 0;
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        r[2].ud[0] = sx(world().mapNo);
        r[3].ud[0] = sx(world().saveDataPtr);
        DC_FIELD(CSaveData, mapNo, call.ram, r[3].uw[0]) = r[2].uw[0];
        for (;;)
        {
        L141680:
            r[20].ud[0] = sx(w.saveMenuConfigRead);
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x141690))
                return;
        L141690:
            DC_FIELD(CSaveData, config14, call.ram, r[2].uw[0]) = r[20].uw[0];
            r[1].ud[0] = 0x10000000;
            if (call.callGuest(8, 0x12cd90, 0x1416a4))
                return;
        L1416a4:
            r[1].ud[0] = 0x10000000;
            r[2].ud[0] = 0;
            r[4].ud[0] = 0;
            r[20] = r[4];
            if (call.callGuest(8, 0x140da0, 0x1416bc))
                return;
        L1416bc:
            goto L1416d4;
            r[4] = r[20];
            r[6] = {};
            if (call.callGuest(8, 0x120d70, 0x1416d4))
                return;
        L1416d4:
            w.mainClearedWord = 0;
            r[1].ud[0] = 0x10000000;
            r[2].ud[0] = 0;
            r[4].ud[0] = sx(w.mainMode);
            world().mainModeRunning = r[4].uw[0];
            r[1].ud[0] = r[4].ud[0] < 0xf ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L141adc;
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x2993f0;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x14173c: goto L14173c;
                case 0x141930: goto L141930;
                case 0x141984: goto L141984;
                case 0x141adc: goto L141adc;
                case 0x141a80: goto L141a80;
                case 0x141af8: goto L141af8;
                case 0x1419d8: goto L1419d8;
                case 0x141ab8: goto L141ab8;
                case 0x141a2c: goto L141a2c;
                case 0x141a58: goto L141a58;
                case 0x141a10: goto L141a10;
                case 0x1419ec: goto L1419ec;
                case 0x141710: goto L141710;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L141710:
            if (call.callGuest(8, 0x244c70, 0x141718))
                return;
        L141718:
            r[16] = r[2];
            if (r[16].ud[0] != 0)
            {
                world().mapNo = 0x321;
                r[2].ud[0] = 1;
                w.mainMode = r[2].uw[0];
                goto L141af8;
            L14173c:
                if (call.callGuest(8, 0x1dd2220, 0x141744))
                    return;
            L141744:
                r[16] = r[2];
                r[2].ud[0] = 1;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    world().mainDungeon = 0;
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc440;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x2993d8;
                    if (call.callGuest(8, 0x105568, 0x141770))
                        return;
                L141770:
                    r[2].ud[0] = 2;
                    w.mainMode = r[2].uw[0];
                }
                r[2].ud[0] = 2;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    world().mainDungeon = 1;
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc440;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x2993d8;
                    if (call.callGuest(8, 0x105568, 0x1417a4))
                        return;
                L1417a4:
                    r[2].ud[0] = 2;
                    w.mainMode = r[2].uw[0];
                }
                r[2].ud[0] = 3;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    w.mainMode = r[2].uw[0];
                    world().mainDungeon = 0;
                }
                r[2].ud[0] = 5;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    w.mainMode = r[2].uw[0];
                }
                r[2].ud[0] = 1;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 0x190;
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x141d30, 0x1417ec))
                        return;
                L1417ec:
                    r[20] = {};
                    goto L14182c;
                    for (;;)
                    {
                    L1417f8:
                        r[2].ud[0] = 0x1cd0000;
                        r[4].ud[0] = 0x1cd4140;
                        r[5] = r[20];
                        if (call.callGuest(8, 0x157b50, 0x14180c)) // GetCharaName__9CSaveDataFi
                            return;
                    L14180c:
                        r[3].ud[0] = sx((r[20].uw[0] << 6) + call.sp());
                        r[4].ud[0] = sx(r[3].uw[0] + 0x70);
                        r[5] = r[2];
                        r[6].ud[0] = 0x40;
                        if (call.callGuest(8, 0x1033b0, 0x141828))
                            return;
                    L141828:
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    L14182c:
                        r[2].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1417f8))
                            return;
                    }
                    r[2].ud[0] = 0x1cd0000;
                    r[4].ud[0] = 0x1cd4140;
                    r[2].ud[0] = 0x1ce0000;
                    r[5].ud[0] = 0x1ce7300;
                    if (call.callGuest(8, 0x158940, 0x141850)) // ConvertConfig__9CSaveDataFP13SV_CONFIG_SYS
                        return;
                L141850:
                    r[2].ud[0] = 0x1cd0000;
                    r[4].ud[0] = 0x1cd4140;
                    r[5] = {};
                    r[2].ud[0] = 0x10000;
                    r[6].ud[0] = r[2].ud[0] | 0x31c0;
                    if (call.callGuest(8, 0x103568, 0x14186c))
                        return;
                L14186c:
                    r[2].ud[0] = 0x1cd0000;
                    r[4].ud[0] = 0x1cd4140;
                    if (call.callGuest(8, 0x158b60, 0x14187c)) // Initialize__9CSaveDataFv
                        return;
                L14187c:
                    r[2].ud[0] = 0x1cd0000;
                    r[4].ud[0] = 0x1cd4140;
                    r[2].ud[0] = 0x1ce0000;
                    r[5].ud[0] = 0x1ce7300;
                    if (call.callGuest(8, 0x158a00, 0x141894)) // InvertConfig__9CSaveDataFP13SV_CONFIG_SYS
                        return;
                L141894:
                    r[20] = {};
                    goto L1418d4;
                    for (;;)
                    {
                    L1418a0:
                        r[2].ud[0] = 0x1cd0000;
                        r[4].ud[0] = 0x1cd4140;
                        r[5] = r[20];
                        if (call.callGuest(8, 0x157b50, 0x1418b4)) // GetCharaName__9CSaveDataFi
                            return;
                    L1418b4:
                        r[3].ud[0] = sx((r[20].uw[0] << 6) + call.sp());
                        r[4] = r[2];
                        r[5].ud[0] = sx(r[3].uw[0] + 0x70);
                        r[6].ud[0] = 0x40;
                        if (call.callGuest(8, 0x1033b0, 0x1418d0))
                            return;
                    L1418d0:
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    L1418d4:
                        r[2].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1418a0))
                            return;
                    }
                    if (call.callGuest(8, 0x142c70, 0x1418e8)) // TrialStart__Fv
                        return;
                }
            L1418e8:
                r[2].ud[0] = 4;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 0x321;
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x141d30, 0x141904))
                        return;
                }
            L141904:
                r[2].ud[0] = 2;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 4;
                    r[5].ud[0] = 0x1e;
                    r[6] = r[4];
                    r[7].ud[0] = 5;
                    if (call.callGuest(8, 0x159200, 0x141928))
                        return;
                L141928:
                    goto L141af8;
                L141930:
                    if (r[17].ud[0] != 0)
                    {
                        r[16].ud[0] = 1;
                        r[4].ud[0] = 0x320;
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x141d30, 0x14194c))
                            return;
                    L14194c:
                        r[17] = {};
                        goto L141af8;
                    }
                    if (call.callGuest(8, 0x1dc8eb0, 0x141960))
                        return;
                L141960:
                    r[16] = r[2];
                    if (r[16].ud[0] != 0)
                    {
                        r[4].ud[0] = 0x320;
                        r[5].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x141d30, 0x14197c))
                            return;
                    L14197c:
                        goto L141af8;
                    L141984:
                        if (call.callGuest(8, 0x1797e0, 0x14198c))
                            return;
                    L14198c:
                        r[16] = r[2];
                        r[2].ud[0] = 1;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            w.mainMode = 0;
                        }
                        r[2].ud[0] = 2;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            w.mainMode = r[2].uw[0];
                        }
                        if (r[16].ud[0] != 0)
                        {
                            r[2].ud[0] = 7;
                            w.mainMode = r[2].uw[0];
                        }
                        r[2].ud[0] = 3;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            w.mainMode = r[2].uw[0];
                            goto L141af8;
                        L1419d8:
                            if (call.callGuest(8, 0x141e60, 0x1419e0))
                                return;
                        L1419e0:
                            r[16] = r[2];
                            goto L141af8;
                        L1419ec:
                            if (call.callGuest(8, 0x142c10, 0x1419f4)) // LoopSave__Fv
                                return;
                        L1419f4:
                            r[16] = r[2];
                            if (r[16].ud[0] != 0)
                            {
                                r[2].ud[0] = 7;
                                w.mainMode = r[2].uw[0];
                                goto L141af8;
                            L141a10:
                                r[16] = r[21];
                                if (r[21].ud[0] != 0)
                                {
                                    r[2].ud[0] = 7;
                                    w.mainMode = r[2].uw[0];
                                    goto L141af8;
                                L141a2c:
                                    if (call.callGuest(8, 0x142880, 0x141a34))
                                        return;
                                L141a34:
                                    r[16] = r[2];
                                    if (r[16].ud[0] != 0)
                                    {
                                        world().mapNo = 0x321;
                                        r[2].ud[0] = 1;
                                        w.mainMode = r[2].uw[0];
                                        goto L141af8;
                                    L141a58:
                                        if (call.callGuest(8, 0x142c60, 0x141a60)) // TrialEndLoop__Fv
                                            return;
                                    L141a60:
                                        r[16] = r[2];
                                        if (r[16].ud[0] != 0)
                                        {
                                            r[2].ud[0] = 0x320;
                                            world().mapNo = r[2].uw[0];
                                            w.mainMode = 0;
                                            goto L141af8;
                                        L141a80:
                                            if (call.callGuest(8, 0x1daf970, 0x141a88))
                                                return;
                                        L141a88:
                                            r[16] = r[2];
                                            if (r[16].ud[0] != 0)
                                            {
                                                w.mainMode = 0;
                                            }
                                            if (r[16].ud[0] != 0)
                                            {
                                                r[4] = {};
                                                r[5].ud[0] = sx(0xffffffff);
                                                if (call.callGuest(8, 0x141d30, 0x141ab0))
                                                    return;
                                            L141ab0:
                                                goto L141af8;
                                            L141ab8:
                                                if (call.callGuest(8, 0x1dc1510, 0x141ac0))
                                                    return;
                                            L141ac0:
                                                r[16] = r[2];
                                                if (r[16].ud[0] != 0)
                                                {
                                                    r[2].ud[0] = 3;
                                                    w.mainMode = r[2].uw[0];
                                                    goto L141af8;
                                                L141adc:
                                                    if (call.callGuest(8, 0x1dad980, 0x141ae4))
                                                        return;
                                                L141ae4:
                                                    r[16] = r[2];
                                                    if (r[16].ud[0] != 0)
                                                    {
                                                        r[2].ud[0] = 7;
                                                        w.mainMode = r[2].uw[0];
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        L141af8:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12ad70, 0x141b08))
                return;
        L141b08:
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x141b14))
                return;
        L141b14:
            r[2].ud[0] = 0 < sx(DC_FIELD(CSaveData, vibration, call.ram, r[2].uw[0])) ? 1 : 0;
            r[5].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b9b0, 0x141b34))
                return;
        L141b34:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b140, 0x141b44))
                return;
        L141b44:
            if (call.callGuest(8, 0x12d100, 0x141b4c))
                return;
        L141b4c:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x12b840, 0x141b60))
                return;
        L141b60:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 2;
                if (call.callGuest(8, 0x12b840, 0x141b7c))
                    return;
            L141b7c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 4;
                    if (call.callGuest(8, 0x12b840, 0x141b98))
                        return;
                L141b98:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x12b840, 0x141bb4))
                            return;
                    }
                }
            }
        L141bb4:
            if (r[16].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x141680))
                return;
        }
        if (call.callGuest(8, 0x12cd90, 0x141bc4))
            return;
    L141bc4:
        if (call.callGuest(8, 0x12d100, 0x141bcc))
            return;
    L141bcc:
        r[4] = {};
        r[5] = {};
        r[3].ud[0] = sx(world().nextMapNo);
        if (sd(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(world().mapNo);
            w.mainOldMap = r[2].uw[0];
            r[1].ud[0] = sd(r[3].ud[0]) < 200 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                w.mainMode = r[2].uw[0];
                world().mapNo = r[3].uw[0];
            }
            else
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 300 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    w.mainMode = 3;
                    world().mapNo = r[3].uw[0];
                    w.mainSubMap = r[3].uw[0] - 0xc8;
                    r[2].ud[0] = sx(w.mainSubMap);
                    world().mainDungeon = r[2].uw[0];
                    goto L141cc0;
                }
                r[2].ud[0] = 0x190;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    w.mainMode = r[2].uw[0];
                    world().mapNo = r[3].uw[0];
                    w.mainSubMap = 0;
                    world().mainDungeon = 0;
                    goto L141cc0;
                }
                r[2].ud[0] = sd(r[3].ud[0]) < 800 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    world().mainDungeon = 0;
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc440;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x2993e0;
                    if (call.callGuest(8, 0x105568, 0x141c90))
                        return;
                L141c90:
                    r[3].ud[0] = sx(world().nextMapNo);
                    r[2].ud[0] = 0x320;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        w.mainMode = 0;
                    }
                    r[2].ud[0] = 0x321;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        w.mainMode = r[2].uw[0];
                    }
                    world().mapNo = r[3].uw[0];
                    w.mainSubMap = 0;
                }
            }
        L141cc0:
            r[3].ud[0] = sx(world().nextMapNo);
            r[2].ud[0] = 0x3e8;
            if (r[3].ud[0] == r[2].ud[0])
            {
                world().mapNo = 0xffffffff;
                w.mainSubMap = 0;
                w.mainMode = 0xd;
                r[2].ud[0] = 2;
                w.saveMenuMode = r[2].uw[0];
            }
        }
        if (call.callGuest(8, 0x142c80, 0x141cf4)) // CheckTrialEnd__Fv
            return;
    L141cf4:
        if (r[2].ud[0] != 0)
        {
            w.mainMode = 0xb;
            r[2].ud[0] = sx(0xffffffff);
            world().mapNo = r[2].uw[0];
            w.mainSubMap = r[2].uw[0];
        }
        for (;;)
        {
        L141d10:
            if (call.callGuest(8, 0x13ee30, 0x141d18)) // ReadBGSync__Fv
                return;
        L141d18:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x141d10))
                return;
        }
        if (call.checkpoint(32, 0x14129c))
            return;
        goto L14129c;
        call.close(0x1f0, saves);
    }
    DC_RESUMES(0x1410b0, 0x1410d8, 0x141134, 0x14113c, 0x141148, 0x141160, 0x1411a0, 0x1411b0, 0x1411b8, 0x1411d0,
               0x1411e0, 0x1411f4, 0x141210, 0x14122c, 0x141248, 0x1411c4, 0x14127c, 0x1412c0, 0x1412d0, 0x1412d8,
               0x141304, 0x14132c, 0x14140c, 0x14141c, 0x141468, 0x1414dc, 0x141534, 0x1415b0, 0x141588, 0x1415b8,
               0x141548, 0x141448, 0x141568, 0x141578, 0x141558, 0x141458, 0x141450, 0x141460, 0x141470, 0x141478,
               0x141490, 0x1414a4, 0x1414b4, 0x1414d4, 0x1414f4, 0x1414fc, 0x141510, 0x141528, 0x141540, 0x141550,
               0x141560, 0x141570, 0x141580, 0x1415a0, 0x1415a8, 0x1415c8, 0x1415c0, 0x1415e0, 0x141658, 0x141690,
               0x1416a4, 0x1416bc, 0x1416d4, 0x14173c, 0x141930, 0x141984, 0x141adc, 0x141a80, 0x141af8, 0x1419d8,
               0x141ab8, 0x141a2c, 0x141a58, 0x141a10, 0x1419ec, 0x141710, 0x141718, 0x141744, 0x141770, 0x1417a4,
               0x1417ec, 0x14180c, 0x141828, 0x1417f8, 0x141850, 0x14186c, 0x14187c, 0x141894, 0x1418b4, 0x1418d0,
               0x1418a0, 0x1418e8, 0x141904, 0x141928, 0x14194c, 0x141960, 0x14197c, 0x14198c, 0x1419e0, 0x1419f4,
               0x141a34, 0x141a60, 0x141a88, 0x141ab0, 0x141ac0, 0x141ae4, 0x141b08, 0x141b14, 0x141b34, 0x141b44,
               0x141b4c, 0x141b60, 0x141b7c, 0x141b98, 0x141bb4, 0x141680, 0x141bc4, 0x141bcc, 0x141c90, 0x141cf4,
               0x141d18, 0x141d10, 0x14129c);
    DC_WAITS(0x1410b0);

    // void MenuInit(): the menus set up (their data read into the read buffer).
    DC_ROUTINE(0x141d40, "MenuInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x141d50: goto L141d50;
        case 0x141d68: goto L141d68;
        case 0x141d7c: goto L141d7c;
        case 0x141d90: goto L141d90;
        case 0x141da8: goto L141da8;
        case 0x141dc0: goto L141dc0;
        case 0x141de4: goto L141de4;
        case 0x141e48: goto L141e48;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x125990, 0x141d50)) // InitializeDataBuffer
            return;
    L141d50:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab030;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x86a0;
        if (call.callGuest(8, 0x125a90, 0x141d68)) // SetDataBuffer
            return;
    L141d68:
        r[4].ud[0] = 0x2710;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x86a0;
        if (call.callGuest(8, 0x125ae0, 0x141d7c)) // SetPacketReadBuffer
            return;
    L141d7c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x141d90)) // CTextureManager::Initialize
            return;
    L141d90:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251c50;
        if (call.callGuest(8, 0x134260, 0x141da8)) // CTextureManager::EnterTextureFile
            return;
    L141da8:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(w.readBuffer);
        if (call.callGuest(8, 0x133d30, 0x141dc0)) // CTextureManager::LoadTextureBlock
            return;
    L141dc0:
        f[12] = 0;
        f[13] = f[12];
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[14] = f[15];
        if (call.callGuest(8, 0x12e090, 0x141de4)) // MGSetBGColor
            return;
    L141de4:
        r[2].ud[0] = 0x2a0000;
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).texName = 0x2994a0u;
        r[2].ud[0] = 0x10;
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).x = r[2].uw[0];
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).y = r[2].uw[0];
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).boxW = 0x100u;
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).boxH = 0xe0u;
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).texAlpha = 0x40u;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x19;
        r[7].ud[0] = 3;
        if (call.callGuest(8, 0x12b560, 0x141e48)) // CGamePad::SetAutoRepeat
            return;
    L141e48:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x141d40, 0x141d50, 0x141d68, 0x141d7c, 0x141d90, 0x141da8, 0x141dc0, 0x141de4, 0x141e48);

    // void LangsetInit(): the language's set-up (its message files read).
    DC_ROUTINE(0x244b30, "LangsetInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x244b40: goto L244b40;
        case 0x244b58: goto L244b58;
        case 0x244b70: goto L244b70;
        case 0x244b88: goto L244b88;
        case 0x244b9c: goto L244b9c;
        case 0x244bb8: goto L244bb8;
        case 0x244bc8: goto L244bc8;
        case 0x244c08: goto L244c08;
        case 0x244c24: goto L244c24;
        case 0x244c40: goto L244c40;
        case 0x244c54: goto L244c54;
        default: break;
        }
        call.open(0x50, saves);
        if (call.callGuest(8, 0x125990, 0x244b40)) // InitializeDataBuffer
            return;
    L244b40:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab010;
        r[2].ud[0] = 0x30000;
        r[5].ud[0] = r[2].ud[0] | 0xd40;
        if (call.callGuest(8, 0x125a90, 0x244b58)) // SetDataBuffer
            return;
    L244b58:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab020;
        r[2].ud[0] = 0x70000;
        r[5].ud[0] = r[2].ud[0] | 0xa120;
        if (call.callGuest(8, 0x125a90, 0x244b70)) // SetDataBuffer
            return;
    L244b70:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab030;
        r[2].ud[0] = 0x40000;
        r[5].ud[0] = r[2].ud[0] | 0x93e0;
        if (call.callGuest(8, 0x125a90, 0x244b88)) // SetDataBuffer
            return;
    L244b88:
        r[4].ud[0] = 0x9c40;
        r[2].ud[0] = 0x40000;
        r[5].ud[0] = r[2].ud[0] | 0x93e0;
        if (call.callGuest(8, 0x125ae0, 0x244b9c)) // SetPacketReadBuffer
            return;
    L244b9c:
        f[12] = 0;
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x12e090, 0x244bb8)) // MGSetBGColor
            return;
    L244bb8:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x296630;
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[3].ud[0] = 3;
        for (;;)
        {
        L244bc8:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x244bc8))
                return;
        }
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[2] = word(call, r[5].uw[0] + 0x8);
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x244c08)) // CTextureManager::Initialize
            return;
    L244c08:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[7].ud[0] = sx(w.readBuffer);
        if (call.callGuest(8, 0x133d60, 0x244c24)) // CTextureManager::LoadTextureBlock
            return;
    L244c24:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x12b560, 0x244c40)) // CGamePad::SetAutoRepeat
            return;
    L244c40:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x244c54)) // CGamePad::MenuModeOn
            return;
    L244c54:
        gpWord(call, -0x6818) = 0;
        world().langsetCursor = 0;
        world().langsetProc = 0;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x244b30, 0x244b40, 0x244b58, 0x244b70, 0x244b88, 0x244b9c, 0x244bb8, 0x244bc8, 0x244c08, 0x244c24,
               0x244c40, 0x244c54);

    // LangsetProc(): it calls CGamePad::Down.
    DC_ROUTINE(0x244d60, "LangsetProc__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x244d7c: goto L244d7c;
        case 0x244da4: goto L244da4;
        case 0x244df4: goto L244df4;
        case 0x244e10: goto L244e10;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x244d7c)) // CGamePad::Down
            return;
    L244d7c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().langsetCursor - 0x1);
            world().langsetCursor = r[2].uw[0];
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x244da4)) // CGamePad::Down
            return;
    L244da4:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().langsetCursor + 0x1);
            world().langsetCursor = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().langsetCursor);
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 4;
            world().langsetCursor = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().langsetCursor);
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            world().langsetCursor = 0;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x800;
        if (call.callGuest(8, 0x12b870, 0x244df4)) // CGamePad::Down
            return;
    L244df4:
        if (r[2].ud[0] != 0)
            goto L244e18;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x244e10)) // CGamePad::Down
            return;
    L244e10:
        if (r[2].ud[0] != 0)
        {
        L244e18:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2] = {};
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x244d60, 0x244d7c, 0x244da4, 0x244df4, 0x244e10);

    // LangsetDraw(): it calls setbilinear, GetVif1Packet, CTextureManager::ReloadTexture, Fader::Get,
    // CTextureManager::GetTexture, set2DSprite.
    DC_ROUTINE(0x244e40, "LangsetDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x244e68: goto L244e68;
        case 0x244e74: goto L244e74;
        case 0x244ec0: goto L244ec0;
        case 0x244ed8: goto L244ed8;
        case 0x244f10: goto L244f10;
        case 0x244f1c: goto L244f1c;
        case 0x244f3c: goto L244f3c;
        case 0x244f58: goto L244f58;
        case 0x244f8c: goto L244f8c;
        case 0x244f98: goto L244f98;
        case 0x244fb8: goto L244fb8;
        case 0x244fd4: goto L244fd4;
        case 0x245008: goto L245008;
        case 0x245014: goto L245014;
        case 0x245034: goto L245034;
        case 0x245050: goto L245050;
        case 0x245084: goto L245084;
        case 0x245090: goto L245090;
        case 0x2450b0: goto L2450b0;
        case 0x2450cc: goto L2450cc;
        case 0x245100: goto L245100;
        case 0x24510c: goto L24510c;
        case 0x24512c: goto L24512c;
        case 0x245148: goto L245148;
        case 0x24517c: goto L24517c;
        case 0x245188: goto L245188;
        case 0x2451a8: goto L2451a8;
        case 0x2451c4: goto L2451c4;
        default: break;
        }
        call.open(0x70, saves);
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x244e68)) // setbilinear
            return;
    L244e68:
        r[5] = {};
        goto L244e90;
        for (;;)
        {
        L244e74:
            r[4].ud[0] = 0x40;
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(0x1dabc80u + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L244e90:
            r[2].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x244e74))
                return;
        }
        r[4].ud[0] = 0x80;
        r[3].ud[0] = sx(world().langsetCursor << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(0x1dabc80u + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        if (call.callGuest(8, 0x12e280, 0x244ec0)) // GetVif1Packet
            return;
    L244ec0:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x244ed8)) // CTextureManager::ReloadTexture
            return;
    L244ed8:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x60) = 0x9e;
        r[17].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(ScreenRect, y, call.ram, r[17].uw[0]) = 0;
        r[18].ud[0] = sx(call.sp() + 0x68);
        DC_MEMBER(ScreenRect, width, call.ram, r[18].uw[0]) = 0x144;
        r[2].ud[0] = 0x5a;
        r[19].ud[0] = sx(call.sp() + 0x6c);
        DC_MEMBER(ScreenRect, height, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6818));
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x245270, 0x244f10)) // Fader::Get
            return;
    L244f10:
        r[16] = r[2];
        if (call.callGuest(8, 0x12e280, 0x244f1c)) // GetVif1Packet
            return;
    L244f1c:
        r[20] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fe10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x244f3c)) // CTextureManager::GetTexture
            return;
    L244f3c:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[20];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[6];
        if (call.callGuest(8, 0x15f090, 0x244f58)) // set2DSprite
            return;
    L244f58:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x60) = 0x9e;
        DC_MEMBER(ScreenRect, y, call.ram, r[17].uw[0]) = 0x5f;
        DC_MEMBER(ScreenRect, width, call.ram, r[18].uw[0]) = 0x144;
        r[2].ud[0] = 0x3c;
        DC_MEMBER(ScreenRect, height, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6818));
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(langsetAlpha(call.ram).row0Alpha);
        if (call.callGuest(8, 0x245270, 0x244f8c)) // Fader::Get
            return;
    L244f8c:
        r[16] = r[2];
        if (call.callGuest(8, 0x12e280, 0x244f98)) // GetVif1Packet
            return;
    L244f98:
        r[20] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fe10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x244fb8)) // CTextureManager::GetTexture
            return;
    L244fb8:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[20];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[6];
        if (call.callGuest(8, 0x15f090, 0x244fd4)) // set2DSprite
            return;
    L244fd4:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x60) = 0x9e;
        DC_MEMBER(ScreenRect, y, call.ram, r[17].uw[0]) = 0x9c;
        DC_MEMBER(ScreenRect, width, call.ram, r[18].uw[0]) = 0x144;
        r[2].ud[0] = 0x3c;
        DC_MEMBER(ScreenRect, height, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6818));
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(langsetAlpha(call.ram).row1Alpha);
        if (call.callGuest(8, 0x245270, 0x245008)) // Fader::Get
            return;
    L245008:
        r[16] = r[2];
        if (call.callGuest(8, 0x12e280, 0x245014)) // GetVif1Packet
            return;
    L245014:
        r[20] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fe10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x245034)) // CTextureManager::GetTexture
            return;
    L245034:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[20];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[6];
        if (call.callGuest(8, 0x15f090, 0x245050)) // set2DSprite
            return;
    L245050:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x60) = 0x9e;
        DC_MEMBER(ScreenRect, y, call.ram, r[17].uw[0]) = 0xd9;
        DC_MEMBER(ScreenRect, width, call.ram, r[18].uw[0]) = 0x144;
        r[2].ud[0] = 0x3c;
        DC_MEMBER(ScreenRect, height, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6818));
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(langsetAlpha(call.ram).row2Alpha);
        if (call.callGuest(8, 0x245270, 0x245084)) // Fader::Get
            return;
    L245084:
        r[16] = r[2];
        if (call.callGuest(8, 0x12e280, 0x245090)) // GetVif1Packet
            return;
    L245090:
        r[20] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fe10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x2450b0)) // CTextureManager::GetTexture
            return;
    L2450b0:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[20];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[6];
        if (call.callGuest(8, 0x15f090, 0x2450cc)) // set2DSprite
            return;
    L2450cc:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x60) = 0x9e;
        DC_MEMBER(ScreenRect, y, call.ram, r[17].uw[0]) = 0x116;
        DC_MEMBER(ScreenRect, width, call.ram, r[18].uw[0]) = 0x144;
        r[2].ud[0] = 0x3c;
        DC_MEMBER(ScreenRect, height, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6818));
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(langsetAlpha(call.ram).row3Alpha);
        if (call.callGuest(8, 0x245270, 0x245100)) // Fader::Get
            return;
    L245100:
        r[16] = r[2];
        if (call.callGuest(8, 0x12e280, 0x24510c)) // GetVif1Packet
            return;
    L24510c:
        r[20] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fe10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x24512c)) // CTextureManager::GetTexture
            return;
    L24512c:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[20];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[6];
        if (call.callGuest(8, 0x15f090, 0x245148)) // set2DSprite
            return;
    L245148:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x60) = 0x9e;
        DC_MEMBER(ScreenRect, y, call.ram, r[17].uw[0]) = 0x153;
        DC_MEMBER(ScreenRect, width, call.ram, r[18].uw[0]) = 0x144;
        r[2].ud[0] = 0x3c;
        DC_MEMBER(ScreenRect, height, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6818));
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(langsetAlpha(call.ram).row4Alpha);
        if (call.callGuest(8, 0x245270, 0x24517c)) // Fader::Get
            return;
    L24517c:
        r[16] = r[2];
        if (call.callGuest(8, 0x12e280, 0x245188)) // GetVif1Packet
            return;
    L245188:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fe10;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x2451a8)) // CTextureManager::GetTexture
            return;
    L2451a8:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[6];
        if (call.callGuest(8, 0x15f090, 0x2451c4)) // set2DSprite
            return;
    L2451c4:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x244e40, 0x244e68, 0x244e74, 0x244ec0, 0x244ed8, 0x244f10, 0x244f1c, 0x244f3c, 0x244f58, 0x244f8c,
               0x244f98, 0x244fb8, 0x244fd4, 0x245008, 0x245014, 0x245034, 0x245050, 0x245084, 0x245090, 0x2450b0,
               0x2450cc, 0x245100, 0x24510c, 0x24512c, 0x245148, 0x24517c, 0x245188, 0x2451a8, 0x2451c4);

    // Fader::In(): a leaf (no calls).
    DC_ROUTINE(0x2451f0, "In__5FaderFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(Fader, level, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_FIELD(Fader, level, call.ram, r[4].uw[0]) = r[2].uw[0] + 0x4;
            r[2].ud[0] = sx(DC_FIELD(Fader, level, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x80;
                DC_FIELD(Fader, level, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // Fader::Out(): a leaf (no calls).
    DC_ROUTINE(0x245240, "Out__5FaderFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(Fader, level, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] - 0x4);
            DC_FIELD(Fader, level, call.ram, r[4].uw[0]) = r[2].uw[0];
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // Fader::Get(int): it calls fptosi.
    DC_ROUTINE(0x245270, "Get__5FaderFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2452a8: goto L2452a8;
        default: break;
        }
        call.open(0x10, saves);
        f[1] = bozo::ps2f::fromInt(DC_FIELD(Fader, level, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x43000000;
        f[0] = bozo::ps2f::fromInt(r[5].uw[0]);
        f[12] = bozo::fmul(call.ctx, bozo::fdiv(call.ctx, f[1], r[2].uw[0]), f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2452a8)) // fptosi
            return;
    L2452a8:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x245270, 0x2452a8);

    // MapJump(int, int): a leaf (no calls).
    DC_ROUTINE(0x141d30, "MapJump__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        world().nextMapNo = r[4].uw[0];
        world().startEventNo = r[5].uw[0];
        return;
    }

    // LangsetLoop(): it calls sceVif1PkCall, sceVif1PkTerminate, Fader::In, LangsetProc, Fader::Out, LangsetDraw.
    DC_ROUTINE(0x244c70, "LangsetLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x244c90: goto L244c90;
        case 0x244c9c: goto L244c9c;
        case 0x244cd4: goto L244cd4;
        case 0x244cf4: goto L244cf4;
        case 0x244d18: goto L244d18;
        case 0x244d40: goto L244d40;
        default: break;
        }
        call.open(0x10, saves);
        goto L244c9c;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x244c90)) // sceVif1PkCall
            return;
    L244c90:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x244c9c)) // sceVif1PkTerminate
            return;
    L244c9c:
        r[3].ud[0] = sx(world().langsetProc);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L244d0c;
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L244d38;
            }
            r[4].ud[0] = sx(call.gpRelative(-0x6818));
            if (call.callGuest(8, 0x2451f0, 0x244cd4)) // Fader::In
                return;
        L244cd4:
            if (r[2].ud[0] == 0)
                goto L244d38;
            r[2].ud[0] = 1;
            world().langsetProc = r[2].uw[0];
        }
        else
        {
            if (call.callGuest(8, 0x244d60, 0x244cf4)) // LangsetProc
                return;
        L244cf4:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                world().langsetProc = r[2].uw[0];
                goto L244d38;
            L244d0c:
                r[4].ud[0] = sx(call.gpRelative(-0x6818));
                if (call.callGuest(8, 0x245240, 0x244d18)) // Fader::Out
                    return;
            L244d18:
                if (r[2].ud[0] != 0)
                {
                    world().languageCode = world().langsetCursor + 0x2;
                    r[2].ud[0] = 1;
                    goto L244d44;
                }
            }
        }
    L244d38:
        if (call.callGuest(8, 0x244e40, 0x244d40)) // LangsetDraw
            return;
    L244d40:
        r[2] = {};
    L244d44:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x244c70, 0x244c90, 0x244c9c, 0x244cd4, 0x244cf4, 0x244d18, 0x244d40);
}
