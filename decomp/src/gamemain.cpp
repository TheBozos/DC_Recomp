// The game's main loop (main): the mode it runs, the map that picks the next one, its ending flag and statics left
// guest RAM for the native world (world.h: mainMode, mainSubMap, saveMenuMode, main...).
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
    DC_ROUTINE(0x1410b0, "main", calls, none)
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
    DC_FUNCTION(0x141d40, "MenuInit__Fv", void, MenuInit, ())
    {
        InitializeDataBuffer();
        SetDataBuffer(0x2ab030, 100000);
        SetPacketReadBuffer(10000, 100000);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_EnterTextureFile(0x1c75870, 0x251c50);
        CTextureManager_LoadTextureBlock(0x1c75870, -1, world().readBuffer);
        MGSetBGColor2(0.0f, 0.0f, 128.0f, 128.0f);
        menuDebugFont().texName = 0x2994a0;
        menuDebugFont().x = 16;
        menuDebugFont().y = 16;
        menuDebugFont().boxW = 256;
        menuDebugFont().boxH = 224;
        menuDebugFont().texAlpha = 64;
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 25, 3);
    }

    // void LangsetInit(): the language's set-up (its message files read).
    DC_FUNCTION(0x244b30, "LangsetInit__Fv", void, LangsetInit, ())
    {
        Frame<0x50> frame;
        World &w = world();
        InitializeDataBuffer();
        SetDataBuffer(0x2ab010, 200000);
        SetDataBuffer(0x2ab020, 500000);
        SetDataBuffer(0x2ab030, 300000);
        SetPacketReadBuffer(40000, 300000);
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
        int i = 0x296630;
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
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock3(0x1c75870, -1, frame + 0x10, w.readBuffer);
        CGamePad_SetAutoRepeat(0x1cbc540, 20480, 30, 9);
        CGamePad_MenuModeOn(0x1cbc540, 120);
        *Pointer<uint32_t>(0x2a2fd8) = 0;
        w.langsetCursor = 0;
        w.langsetProc = 0;
    }

    // LangsetProc(): it calls CGamePad::Down.
    DC_FUNCTION(0x244d60, "LangsetProc__Fv", int, LangsetProc, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 4096))
            w.langsetCursor--;
        if (CGamePad_Down(0x1cbc540, 16384))
            w.langsetCursor++;
        if (int(w.langsetCursor) < 0)
            w.langsetCursor = 4;
        if (int(w.langsetCursor) >= 5)
            w.langsetCursor = 0;
        if (!CGamePad_Down(0x1cbc540, 2048) && !CGamePad_Down(0x1cbc540, 64))
            return 0;
        return 1;
    }

    // LangsetDraw(): it calls setbilinear, GetVif1Packet, CTextureManager::ReloadTexture, Fader::Get,
    // CTextureManager::GetTexture, set2DSprite.
    DC_FUNCTION(0x244e40, "LangsetDraw__Fv", void, LangsetDraw, ())
    {
        Frame<0x70> frame;
        setbilinear(1);
        for (int i = 0; turn(i < 5); i++)
            *Pointer<uint32_t>((i << 2) + 0x1dabc80) = 64;
        *Pointer<uint32_t>((world().langsetCursor << 2) + 0x1dabc80) = 128;
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        int n = frame + 0x64;
        Member(ScreenRect, y, uint32_t(n)) = 0;
        int n2 = frame + 0x68;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        int n3 = frame + 0x6c;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x5a)).bits;
        int n4 = Fader_Get(0x2a2fd8, 128);
        int vif1Packet = GetVif1Packet();
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n5 = frame + 0x60;
        set2DSprite4(vif1Packet, texture2, n5, n5, n4 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x5f)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n6 = Fader_Get(0x2a2fd8, langsetAlpha().row0Alpha);
        int vif1Packet2 = GetVif1Packet();
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n7 = frame + 0x60;
        set2DSprite4(vif1Packet2, texture22, n7, n7, n6 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x9c)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n8 = Fader_Get(0x2a2fd8, langsetAlpha().row1Alpha);
        int vif1Packet3 = GetVif1Packet();
        int texture23 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n9 = frame + 0x60;
        set2DSprite4(vif1Packet3, texture23, n9, n9, n8 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0xd9)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n10 = Fader_Get(0x2a2fd8, langsetAlpha().row2Alpha);
        int vif1Packet4 = GetVif1Packet();
        int texture24 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n11 = frame + 0x60;
        set2DSprite4(vif1Packet4, texture24, n11, n11, n10 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x116)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n12 = Fader_Get(0x2a2fd8, langsetAlpha().row3Alpha);
        int vif1Packet5 = GetVif1Packet();
        int texture25 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n13 = frame + 0x60;
        set2DSprite4(vif1Packet5, texture25, n13, n13, n12 & 255);
        Pointer<ScreenRect>(frame + 0x60)->x = Float(Float::raw(0x9e)).bits;
        Member(ScreenRect, y, uint32_t(n)) = Float(Float::raw(0x153)).bits;
        Member(ScreenRect, width, uint32_t(n2)) = Float(Float::raw(0x144)).bits;
        Member(ScreenRect, height, uint32_t(n3)) = Float(Float::raw(0x3c)).bits;
        int n14 = Fader_Get(0x2a2fd8, langsetAlpha().row4Alpha);
        int vif1Packet6 = GetVif1Packet();
        int texture26 = CTextureManager_GetTexture2(0x1c75870, 0x29fe10, -1);
        int n15 = frame + 0x60;
        set2DSprite4(vif1Packet6, texture26, n15, n15, n14 & 255);
    }

    // Fader::In(): a leaf (no calls).
    DC_FUNCTION(0x2451f0, "In__5FaderFv", int, Fader_In, (Pointer<Fader> self))
    {
        int level = self->level;
        if (level >= 128)
            return 1;
        self->level = level + 4;
        if (int(self->level) >= 129)
            self->level = 128;
        return 0;
    }

    // Fader::Out(): a leaf (no calls).
    DC_FUNCTION(0x245240, "Out__5FaderFv", int, Fader_Out, (Pointer<Fader> self))
    {
        int level = self->level;
        if (level <= 0)
            return 1;
        self->level = level - 4;
        return 0;
    }

    // Fader::Get(int): it calls fptosi.
    DC_FUNCTION(0x245270, "Get__5FaderFi", int, Fader_Get, (Pointer<Fader> self, int a1))
    {
        return fptosi(Float(int(self->level)) / 128.0f * Float(a1));
    }

    // MapJump(int, int): a leaf (no calls).
    DC_FUNCTION(0x141d30, "MapJump__Fii", void, MapJump, (int a0, int a1))
    {
        World &w = world();
        w.nextMapNo = a0;
        w.startEventNo = a1;
    }

    // LangsetLoop(): it calls sceVif1PkCall, sceVif1PkTerminate, Fader::In, LangsetProc, Fader::Out, LangsetDraw.
    DC_FUNCTION(0x244c70, "LangsetLoop__Fv", int, LangsetLoop, ())
    {
        World &w = world();
        int langsetProc = w.langsetProc;
        if (langsetProc == 2)
        {
            if (Fader_Out(0x2a2fd8))
            {
                w.languageCode = w.langsetCursor + 2;
                return 1;
            }
        }
        else if (langsetProc != 1)
        {
            if (!langsetProc && Fader_In(0x2a2fd8))
                w.langsetProc = 1;
        }
        else if (LangsetProc())
            w.langsetProc = 2;
        LangsetDraw();
        return 0;
    }
}
