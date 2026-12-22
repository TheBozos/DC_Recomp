// The town editor's start (EditInit): its words left guest RAM for the native world (world.h: edStarted, edReady,
// edEffectBuffer, edEventFlag4, edIbox1Model, edClearedWord, edMessageBuilt, edInitOnce, debugMenuPickedAlt).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int EditInit(void *): the town editor's start. The frame waits, the play time stops, the pad's menu mode and
    // auto repeat off, the paths built (the edit data's directory), the data buffers set, the editor's allocations
    // (0x1278A0: CEditGround and its arrays), the render info; the map's files (LoadFile), the time, the BGM and
    // sound sources, the script (LoadScript), the follow camera; the textures (LoadTexture), the ground data, the
    // depth of field; the edit data (EditLoad, or from the debug menu's alternate pick on map mode 7 the map's own
    // files: CEditGround::Load, the parts boxes, the grid), the move chara, the villagers' tables and control, the main
    // chara, the fade colour and the camera's angle; the effects' buffer (0x800 bytes, CEffectGroup at gp - 0x6FB8),
    // the message parameters and packs (the language's), the message window (its ClsMes at 0x1D3A090 built once), the
    // system messages, the ibox models, the editor's flags cleared, the work buffer and the item volume. 0.
    // Its words left guest RAM for the native world (world.h: ed..., debugMenuPickedAlt). It calls LoadTexture, which
    // waits for a frame: DC_WAITS (the check runs it as "on").
    DC_ROUTINE(0x178380, "EditInit__FPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1783b8: goto L1783b8;
        case 0x1783c4: goto L1783c4;
        case 0x1783d0: goto L1783d0;
        case 0x1783dc: goto L1783dc;
        case 0x1783ec: goto L1783ec;
        case 0x1783fc: goto L1783fc;
        case 0x178430: goto L178430;
        case 0x178468: goto L178468;
        case 0x178488: goto L178488;
        case 0x1784b0: goto L1784b0;
        case 0x1784d8: goto L1784d8;
        case 0x1784f0: goto L1784f0;
        case 0x178508: goto L178508;
        case 0x178518: goto L178518;
        case 0x17852c: goto L17852c;
        case 0x178540: goto L178540;
        case 0x178554: goto L178554;
        case 0x178568: goto L178568;
        case 0x178580: goto L178580;
        case 0x178594: goto L178594;
        case 0x1785a8: goto L1785a8;
        case 0x1785bc: goto L1785bc;
        case 0x1785d4: goto L1785d4;
        case 0x17862c: goto L17862c;
        case 0x178648: goto L178648;
        case 0x178658: goto L178658;
        case 0x178678: goto L178678;
        case 0x178690: goto L178690;
        case 0x1786a4: goto L1786a4;
        case 0x1786b8: goto L1786b8;
        case 0x1786d0: goto L1786d0;
        case 0x1786e0: goto L1786e0;
        case 0x178700: goto L178700;
        case 0x178718: goto L178718;
        case 0x178728: goto L178728;
        case 0x178748: goto L178748;
        case 0x178760: goto L178760;
        case 0x178770: goto L178770;
        case 0x178790: goto L178790;
        case 0x1787a8: goto L1787a8;
        case 0x1787b8: goto L1787b8;
        case 0x1787d8: goto L1787d8;
        case 0x178804: goto L178804;
        case 0x178810: goto L178810;
        case 0x178824: goto L178824;
        case 0x178838: goto L178838;
        case 0x178850: goto L178850;
        case 0x178874: goto L178874;
        case 0x178894: goto L178894;
        case 0x1788ac: goto L1788ac;
        case 0x1788c8: goto L1788c8;
        case 0x1789fc: goto L1789fc;
        case 0x178a34: goto L178a34;
        case 0x178a44: goto L178a44;
        case 0x178a60: goto L178a60;
        case 0x178a6c: goto L178a6c;
        case 0x178a80: goto L178a80;
        case 0x178a88: goto L178a88;
        case 0x178aa0: goto L178aa0;
        case 0x178ab4: goto L178ab4;
        case 0x178ac4: goto L178ac4;
        case 0x178acc: goto L178acc;
        case 0x178bd4: goto L178bd4;
        case 0x178be4: goto L178be4;
        case 0x178bf8: goto L178bf8;
        case 0x178c34: goto L178c34;
        case 0x178c48: goto L178c48;
        case 0x178c60: goto L178c60;
        case 0x178c80: goto L178c80;
        case 0x178c98: goto L178c98;
        case 0x178cb8: goto L178cb8;
        case 0x178cd0: goto L178cd0;
        case 0x178ce0: goto L178ce0;
        case 0x178ce8: goto L178ce8;
        case 0x178cfc: goto L178cfc;
        case 0x178d14: goto L178d14;
        case 0x178d94: goto L178d94;
        case 0x178dc4: goto L178dc4;
        case 0x178dd8: goto L178dd8;
        case 0x178dec: goto L178dec;
        case 0x178e04: goto L178e04;
        case 0x178e50: goto L178e50;
        case 0x178e5c: goto L178e5c;
        case 0x178e14: goto L178e14;
        case 0x178e98: goto L178e98;
        case 0x178ee4: goto L178ee4;
        case 0x178f10: goto L178f10;
        case 0x178f2c: goto L178f2c;
        case 0x178f38: goto L178f38;
        case 0x178f44: goto L178f44;
        case 0x178f68: goto L178f68;
        case 0x178f74: goto L178f74;
        case 0x178f80: goto L178f80;
        case 0x178fd8: goto L178fd8;
        case 0x1790b4: goto L1790b4;
        case 0x1790bc: goto L1790bc;
        case 0x1790cc: goto L1790cc;
        case 0x1790ec: goto L1790ec;
        case 0x179128: goto L179128;
        case 0x179134: goto L179134;
        case 0x17914c: goto L17914c;
        case 0x179164: goto L179164;
        case 0x179184: goto L179184;
        case 0x17919c: goto L17919c;
        case 0x1791b4: goto L1791b4;
        case 0x1791e8: goto L1791e8;
        case 0x179210: goto L179210;
        case 0x179224: goto L179224;
        case 0x179238: goto L179238;
        case 0x179250: goto L179250;
        case 0x17925c: goto L17925c;
        case 0x179264: goto L179264;
        case 0x1792bc: goto L1792bc;
        case 0x1792c8: goto L1792c8;
        case 0x1792dc: goto L1792dc;
        case 0x1792f0: goto L1792f0;
        case 0x1792fc: goto L1792fc;
        case 0x17930c: goto L17930c;
        case 0x179320: goto L179320;
        case 0x179334: goto L179334;
        case 0x17934c: goto L17934c;
        case 0x17936c: goto L17936c;
        case 0x17938c: goto L17938c;
        case 0x1793a8: goto L1793a8;
        case 0x1793bc: goto L1793bc;
        case 0x1793cc: goto L1793cc;
        case 0x1793fc: goto L1793fc;
        case 0x179418: goto L179418;
        case 0x179448: goto L179448;
        case 0x179464: goto L179464;
        case 0x17949c: goto L17949c;
        case 0x1794cc: goto L1794cc;
        case 0x1794dc: goto L1794dc;
        case 0x179504: goto L179504;
        case 0x179540: goto L179540;
        case 0x179554: goto L179554;
        case 0x17956c: goto L17956c;
        case 0x17958c: goto L17958c;
        case 0x1795a8: goto L1795a8;
        case 0x1795bc: goto L1795bc;
        case 0x1795d0: goto L1795d0;
        case 0x1795e4: goto L1795e4;
        case 0x1795f8: goto L1795f8;
        case 0x17960c: goto L17960c;
        case 0x179620: goto L179620;
        case 0x179634: goto L179634;
        case 0x17963c: goto L17963c;
        case 0x17964c: goto L17964c;
        case 0x1796c8: goto L1796c8;
        case 0x1796d4: goto L1796d4;
        case 0x1796e0: goto L1796e0;
        case 0x1796e8: goto L1796e8;
        case 0x1796f0: goto L1796f0;
        case 0x1796f8: goto L1796f8;
        case 0x179700: goto L179700;
        case 0x17971c: goto L17971c;
        case 0x179730: goto L179730;
        case 0x179744: goto L179744;
        case 0x17978c: goto L17978c;
        default: break;
        }
        call.open(0x2a0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[2].ud[0] = sx(0xffffffff);
        world().oldGameMode = r[2].uw[0];
        world().editNowTime = 0;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().mapNo);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x158800, 0x1783b8))
            return;
    L1783b8:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x140f20, 0x1783c4))
            return;
    L1783c4:
        r[4] = {};
        if (call.callGuest(8, 0x12d6d0, 0x1783d0)) // MGFlipWaitVSync__Fi
            return;
    L1783d0:
        r[4].ud[0] = 0xffff;
        if (call.callGuest(8, 0x1697f0, 0x1783dc))
            return;
    L1783dc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x1783ec)) // MenuModeOff__8CGamePadFv
            return;
    L1783ec:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x1783fc)) // AutoRepeatOff__8CGamePadFv
            return;
    L1783fc:
        r[2].ud[0] = sx(world().mapNo);
        world().edNowMap = r[2].uw[0];
        world().edMapNoFlag = 0;
        r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[6].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b4e0;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a948;
            if (call.callGuest(8, 0x105058, 0x178430))
                return;
        }
    L178430:
        r[2].ud[0] = sx(world().mapNo);
        r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[2].uw[0] - 0xa);
            r[1].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1b4e0;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a950;
                if (call.callGuest(8, 0x105058, 0x178468))
                    return;
            L178468:
                goto L178488;
            }
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b4e0;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a958;
            if (call.callGuest(8, 0x105058, 0x178488))
                return;
        }
    L178488:
        r[3].ud[0] = sx(world().edNowMap);
        r[2].ud[0] = 0x63;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3e0;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a960;
            if (call.callGuest(8, 0x105568, 0x1784b0))
                return;
        L1784b0:
            r[2].ud[0] = 1;
            world().edMapNoFlag = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3e0;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a968;
            if (call.callGuest(8, 0x105568, 0x1784d8))
                return;
        L1784d8:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3e0;
            r[2].ud[0] = 0x1d20000;
            r[5].ud[0] = 0x1d1b4e0;
            if (call.callGuest(8, 0x1052f0, 0x1784f0)) // strcat
                return;
        L1784f0:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b3e0;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a970;
            if (call.callGuest(8, 0x1052f0, 0x178508)) // strcat
                return;
        }
    L178508:
        w.edClearedWord[0] = 0;
        w.edClearedWord[1] = 0;
        if (call.callGuest(8, 0x125990, 0x178518)) // InitializeDataBuffer__Fv
            return;
    L178518:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab010;
        r[5].ud[0] = 0x64;
        if (call.callGuest(8, 0x125a90, 0x17852c)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L17852c:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x9c40;
        if (call.callGuest(8, 0x125a90, 0x178540)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L178540:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b3a0;
        r[5].ud[0] = 0x3e80;
        if (call.callGuest(8, 0x125a90, 0x178554)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L178554:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331b0;
        r[5].ud[0] = 0x1f40;
        if (call.callGuest(8, 0x125a90, 0x178568)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L178568:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a060;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0xc138;
        if (call.callGuest(8, 0x125a90, 0x178580)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L178580:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab030;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x125a90, 0x178594)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L178594:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab020;
        r[5].ud[0] = 0x1edc;
        if (call.callGuest(8, 0x125a90, 0x1785a8)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L1785a8:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        r[5].ud[0] = 0x32c8;
        if (call.callGuest(8, 0x125a90, 0x1785bc)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L1785bc:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a050;
        r[2].ud[0] = 0x120000;
        r[5].ud[0] = r[2].ud[0] | 0x8e00;
        if (call.callGuest(8, 0x125a90, 0x1785d4)) // SetDataBuffer__FP14CDataAlloc2_1_i
            return;
    L1785d4:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(dataBuffer(call.ram).used << 4);
        r[1].ud[0] = 0x1d40000;
        r[1].ud[0] = 0xcf0000;
        r[1].ud[0] = r[1].ud[0] | 0x8500;
        r[2].ud[0] = sx((dataBuffer(call.ram).base + r[3].uw[0]) + r[1].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x40000;
        r[2].ud[0] = r[2].ud[0] | 0xf970;
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).used = 0;
        r[4].ud[0] = 0x7530;
        r[2].ud[0] = 0x20000;
        r[5].ud[0] = r[2].ud[0] | 0x22e0;
        if (call.callGuest(8, 0x125ae0, 0x17862c)) // SetPacketReadBuffer__Fii
            return;
    L17862c:
        r[1].ud[0] = 0x1d30000;
        ePartsInfoBuff(call.ram).used = 0;
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x81c;
        if (call.callGuest(8, 0x1278a0, 0x178648))
            return;
    L178648:
        r[4].ud[0] = 0x8190;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b90, 0x178658)) // __nwa__FUiP1
            return;
    L178658:
        r[4] = r[2];
        r[2].ud[0] = 0x170000;
        r[5].ud[0] = 0x170220;
        r[6] = {};
        r[7].ud[0] = 0x2060;
        r[8].ud[0] = 4;
        if (call.callGuest(8, 0x122400, 0x178678)) // __construct_new_array
            return;
    L178678:
        w.edAreas = r[2].uw[0];
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x2097;
        if (call.callGuest(8, 0x1278a0, 0x178690))
            return;
    L178690:
        r[3].ud[0] = 0x20000;
        r[4].ud[0] = r[3].ud[0] | 0x960;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b80, 0x1786a4)) // __nw__FUiP1
            return;
    L1786a4:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x1a59f0, 0x1786b8)) // __ct__11CEditGroundFv
                return;
        }
    L1786b8:
        world().editGround = r[2].uw[0];
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x3f1;
        if (call.callGuest(8, 0x1278a0, 0x1786d0))
            return;
    L1786d0:
        r[4].ud[0] = 0x3f10;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b90, 0x1786e0)) // __nwa__FUiP1
            return;
    L1786e0:
        r[4] = r[2];
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x19a960;
        r[6] = {};
        r[7].ud[0] = 0x2a0;
        r[8].ud[0] = 0x18;
        if (call.callGuest(8, 0x122400, 0x178700)) // __construct_new_array
            return;
    L178700:
        w.edBuildParts = r[2].uw[0];
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x470;
        if (call.callGuest(8, 0x1278a0, 0x178718))
            return;
    L178718:
        r[4].ud[0] = 0x46d0;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b90, 0x178728)) // __nwa__FUiP1
            return;
    L178728:
        r[4] = r[2];
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143530;
        r[6] = {};
        r[7].ud[0] = 0x11b0;
        r[8].ud[0] = 4;
        if (call.callGuest(8, 0x122400, 0x178748)) // __construct_new_array
            return;
    L178748:
        w.edVillagers = r[2].uw[0];
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x2b0;
        if (call.callGuest(8, 0x1278a0, 0x178760))
            return;
    L178760:
        r[4].ud[0] = 0x2a10;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b90, 0x178770)) // __nwa__FUiP1
            return;
    L178770:
        r[4] = r[2];
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x19a960;
        r[6] = {};
        r[7].ud[0] = 0x2a0;
        r[8].ud[0] = 0x10;
        if (call.callGuest(8, 0x122400, 0x178790)) // __construct_new_array
            return;
    L178790:
        w.edParts23 = r[2].uw[0];
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x102;
        if (call.callGuest(8, 0x1278a0, 0x1787a8))
            return;
    L1787a8:
        r[4].ud[0] = 0xfd0;
        r[5] = r[2];
        if (call.callGuest(8, 0x127b90, 0x1787b8)) // __nwa__FUiP1
            return;
    L1787b8:
        r[4] = r[2];
        r[2].ud[0] = 0x1a0000;
        r[5].ud[0] = 0x19a960;
        r[6] = {};
        r[7].ud[0] = 0x2a0;
        r[8].ud[0] = 6;
        if (call.callGuest(8, 0x122400, 0x1787d8)) // __construct_new_array
            return;
    L1787d8:
        w.edParts1 = r[2].uw[0];
        f[13] = 0x41200000;
        f[12] = 0x44480000;
        r[2].ud[0] = 0xffff;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        if (call.callGuest(8, 0x12d6e0, 0x178804)) // MGSetRenderInfo__Ffff
            return;
    L178804:
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1777d0, 0x178810)) // GetEditDataDir__FPc
            return;
    L178810:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a978;
        if (call.callGuest(8, 0x1052f0, 0x178824)) // strcat
            return;
    L178824:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x2c27;
        if (call.callGuest(8, 0x1278a0, 0x178838))
            return;
    L178838:
        world().editMapList = r[2].uw[0];
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x44d;
        if (call.callGuest(8, 0x1278a0, 0x178850))
            return;
    L178850:
        world().interiorInfo = r[2].uw[0];
        r[2].ud[0] = sx(world().edMapNoFlag);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(world().editMapList);
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(world().mapNo);
            if (call.callGuest(8, 0x174390, 0x178874))
                return;
        L178874:
        }
        else
        {
            r[4].ud[0] = sx(world().editMapList);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a990;
            r[6].ud[0] = sx(world().mapNo);
            if (call.callGuest(8, 0x174390, 0x178894))
                return;
        L178894:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a9b0;
            r[5].ud[0] = sx(world().readBuffer);
            r[6].ud[0] = sx(call.sp() + 0x298);
            if (call.callGuest(8, 0x13f360, 0x1788ac)) // LoadFile__FPcPvPi
                return;
        L1788ac:
            r[7].ud[0] = sx(world().readBuffer);
            r[6] = {};
            r[5].ud[0] = sx(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x298));
            r[3] = {};
            r[4] = {};
            goto L1789b4;
        L1788c8:
            r[8].ud[0] = sd(r[2].ud[0]) < 97 ? 1 : 0;
            if (r[8].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 123 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[9].ud[0] = sx(r[4].uw[0] << 2);
                    r[8].ud[0] = sx(word(call, gpWord(call, -0x6f20) + r[9].uw[0]) + r[3].uw[0]);
                    byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    goto L1789b4;
                }
            }
            r[8].ud[0] = sd(r[2].ud[0]) < 48 ? 1 : 0;
            if (r[8].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 58 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[9].ud[0] = sx(r[4].uw[0] << 2);
                    r[8].ud[0] = sx(word(call, gpWord(call, -0x6f20) + r[9].uw[0]) + r[3].uw[0]);
                    byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    goto L1789b4;
                }
            }
            r[8].ud[0] = 0x2f;
            if (r[2].ud[0] != r[8].ud[0])
            {
                r[8].ud[0] = 0x5f;
                if (r[2].ud[0] != r[8].ud[0])
                    goto L17897c;
            }
            r[9].ud[0] = sx(r[4].uw[0] << 2);
            r[8].ud[0] = sx(word(call, gpWord(call, -0x6f20) + r[9].uw[0]) + r[3].uw[0]);
            byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            goto L1789b4;
        L17897c:
            r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[8].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(word(call, gpWord(call, -0x6f20) + r[8].uw[0]) + r[3].uw[0]);
                byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
                r[3] = {};
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            }
            r[1].ud[0] = sd(r[4].ud[0]) < 63 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            L1789b4:
                r[2].ud[0] = byte(call, r[7].uw[0] + r[6].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                r[1].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                r[8].ud[0] = 1;
                if (r[1].ud[0] != 0) r[8].ud[0] = 0;
                if (r[8].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1788c8))
                        return;
                    goto L1788c8;
                }
            }
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(word(call, gpWord(call, -0x6f20) + r[3].uw[0]));
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
        }
        r[4].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x159630, 0x1789fc))
            return;
    L1789fc:
        r[2].ud[0] = sx(world().startEventNo);
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = sx(world().editMapList);
            r[4].ud[0] = sx(DC_FIELD(EditMapInfo, bgmNo, call.ram, r[2].uw[0]));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(world().mainModeRunning);
                r[2].ud[0] = 5;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x159960, 0x178a34))
                        return;
                L178a34:
                }
                else
                {
                    if (call.callGuest(8, 0x159960, 0x178a44))
                        return;
                }
            L178a44:
                r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, world().editMapList));
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    if (call.callGuest(8, 0x157bd0, 0x178a60)) // GetNowTime__9CSaveDataFv
                        return;
                L178a60:
                    f[12] = f[0];
                    if (call.callGuest(8, 0x171480, 0x178a6c)) // EdSetBgmVol__Ff
                        return;
                L178a6c:
                }
                else
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x159b30, 0x178a80))
                        return;
                }
            L178a80:
                if (call.callGuest(8, 0x159350, 0x178a88)) // SndStep__Fv
                    return;
            }
        }
    L178a88:
        r[2].ud[0] = sx(world().editMapList);
        r[4].ud[0] = sx(DC_FIELD(EditMapInfo, soundSet, call.ram, r[2].uw[0]));
        if (sd(r[4].ud[0]) >= 0)
            goto L178abc;
        if (call.callGuest(8, 0x15a440, 0x178aa0))
            return;
    L178aa0:
        if (sd(r[2].ud[0]) < 0)
        {
            r[4] = {};
            if (call.callGuest(8, 0x15a4f0, 0x178ab4))
                return;
        L178ab4:
            goto L178ac4;
        L178abc:
            if (call.callGuest(8, 0x15a4f0, 0x178ac4))
                return;
        }
    L178ac4:
        if (call.callGuest(8, 0x171800, 0x178acc)) // EdInitSoundSrc__Fv
            return;
    L178acc:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).word04 = 0;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).player = world().edChara;
        r[2].ud[0] = 0x1d30000;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).playerTexAnime = 0x1d37450;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).playerTexAnimeCount = 0x80;
        r[2].ud[0] = 0x1d20000;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).villagers = 0x1d25b90;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).villagerCount = 0xa;
        r[2].ud[0] = 0x1d20000;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mesWin[0] = 0x1d1b550;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x8400;
        r[2].ud[0] = sx(world().editMapList + r[1].uw[0]);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).villagerInfo = r[2].uw[0];
        r[3].ud[0] = sx(world().editGround);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).ground = r[3].uw[0];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).fixPartsCount = 0x40;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x5f40;
        r[2].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).fixParts = r[2].uw[0];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).editPartsCount = 0x18;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).editParts = w.edBuildParts;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).playerExtTex = 8;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).charaBlockBase = 0x36;
        r[2].ud[0] = 0x1d20000;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mesWin[0] = 0x1d1b550;
        r[2].ud[0] = 0x1d20000;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mesWin[1] = 0x1d1e4d0;
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = 0x1d22c10;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mesWin[4] = r[2].uw[0];
        if (call.callGuest(8, 0x197220, 0x178bd4))
            return;
    L178bd4:
        world().edEventData = 0;
        world().simpleEvent = 0;
        if (call.callGuest(8, 0x177800, 0x178be4)) // LoadScript__Fv
            return;
    L178be4:
        r[5].ud[0] = sx(world().editMapList + 0x8b0);
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d33190;
        r[3].ud[0] = 5;
        for (;;)
        {
        L178bf8:
            r[2].ud[0] = sx(word(call, r[5].uw[0]));
            r[5].ud[0] = sx(r[5].uw[0] + 0x4);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x4);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x178bf8))
                return;
        }
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        if (call.callGuest(8, 0x124ae0, 0x178c34))
            return;
    L178c34:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x1247d0, 0x178c48))
            return;
    L178c48:
        f[12] = 0x40e00000;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        if (call.callGuest(8, 0x124650, 0x178c60))
            return;
    L178c60:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34840;
        if (call.callGuest(8, 0x124ae0, 0x178c80))
            return;
    L178c80:
        f[12] = 0x41000000;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34840;
        if (call.callGuest(8, 0x124650, 0x178c98))
            return;
    L178c98:
        r[1].ud[0] = 0x1d30000;
        editCamera(call.ram).word2B4 = 0x3f800000;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34840;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x1247d0, 0x178cb8))
            return;
    L178cb8:
        r[2].ud[0] = 0xffffffffc1200000ull;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        if (call.callGuest(8, 0x124bb0, 0x178cd0)) // SetHeight__13CCameraFollowFf
            return;
    L178cd0:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        if (call.callGuest(8, 0x124b10, 0x178ce0)) // FollowOff__13CCameraFollowFv
            return;
    L178ce0:
        if (call.callGuest(8, 0x180c00, 0x178ce8))
            return;
    L178ce8:
        r[2].ud[0] = sx(world().edMapNoFlag);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1815e0, 0x178cfc)) // LoadGroundData__Fv
                return;
        }
    L178cfc:
        r[2].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x83d0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        if (call.callGuest(8, 0x1722a0, 0x178d14)) // EdSetDOF__FP19DEPTH_OF_FIELD_INFO
            return;
    L178d14:
        w.edStarted = 1;
        r[2].ud[0] = 0x1d30000;
        world().talkCamera = 0x1d34540;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1d20000;
        world().editMenuStatus.mode = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        world().editMenuStatus.part = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[1].ud[0] = 0x1d30000;
        debugFont(call.ram).texName = 0x29a9d0;
        r[2].ud[0] = 0x10;
        r[1].ud[0] = 0x1d30000;
        debugFont(call.ram).x = r[2].uw[0];
        r[1].ud[0] = 0x1d30000;
        debugFont(call.ram).y = r[2].uw[0];
        r[1].ud[0] = 0x1d30000;
        debugFont(call.ram).boxW = 0x118;
        r[1].ud[0] = 0x1d30000;
        debugFont(call.ram).boxH = 0xe0;
        r[1].ud[0] = 0x1d30000;
        debugFont(call.ram).texAlpha = 0x40;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d32f70;
        if (call.callGuest(8, 0x170260, 0x178d94))
            return;
    L178d94:
        r[2].ud[0] = sx(world().edMapNoFlag);
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(world().mainModeRunning);
            r[2].ud[0] = 7;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(w.debugMenuPickedAlt);
                if (r[2].ud[0] == 0)
                    goto L178dcc;
            }
            if (call.callGuest(8, 0x177c80, 0x178dc4)) // EditLoad__Fv
                return;
        L178dc4:
            goto L178f60;
        L178dcc:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x1777d0, 0x178dd8)) // GetEditDataDir__FPc
                return;
        L178dd8:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a9e0;
            if (call.callGuest(8, 0x1052f0, 0x178dec)) // strcat
                return;
        L178dec:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(world().readBuffer);
            r[6] = {};
            r[7] = {};
            if (call.callGuest(8, 0x13f3d0, 0x178e04)) // LoadFile2__FPcPvPii
                return;
        L178e04:
            r[16] = r[2];
            r[17] = {};
            goto L178e80;
            for (;;)
            {
            L178e14:
                r[3].ud[0] = sx(((((r[17].uw[0] << 3) - r[17].uw[0]) << 2) + r[17].uw[0]) << 3);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d19c5cu + r[3].uw[0]);
                DC_MEMBER(EditPartRecord, inUse, call.ram, r[2].uw[0]) = 1;
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d19bf0;
                r[5] = r[17];
                if (call.callGuest(8, 0x199fd0, 0x178e50))
                    return;
            L178e50:
                r[5] = {};
                goto L178e70;
                for (;;)
                {
                L178e5c:
                    r[4].ud[0] = 1;
                    r[3].ud[0] = sx((r[5].uw[0] << 5) + r[2].uw[0]);
                    DC_MEMBER(EditPartPiece, got, call.ram, r[3].uw[0] + 0x2c) = r[4].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L178e70:
                    r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x178e5c))
                        return;
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L178e80:
                r[2].ud[0] = sd(r[17].ud[0]) < 22 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x178e14))
                    return;
            }
            r[5] = {};
            goto L178ec8;
            for (;;)
            {
            L178e98:
                r[2].ud[0] = 0xf;
                bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                r[2].ud[0] = call.ctx->hi;
                r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                r[3].ud[0] = sx(r[5].uw[0] << 3);
                r[2].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(0x1d1b224u + r[3].uw[0]);
                word(call, r[2].uw[0]) = r[4].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L178ec8:
                r[2].ud[0] = sd(r[5].ud[0]) < 36 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x178e98))
                    return;
            }
            r[2].ud[0] = 0x270000;
            r[5].ud[0] = 0x269350;
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[3].ud[0] = 5;
            for (;;)
            {
            L178ee4:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x178ee4))
                    return;
            }
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = {};
            if (call.callGuest(8, 0x1581a0, 0x178f10)) // GetElemData__9CSaveDataFi
                return;
        L178f10:
            r[17] = r[2];
            if (r[16].ud[0] != 0)
            {
                r[5].ud[0] = sx(world().readBuffer);
                r[4].ud[0] = sx(world().editGround);
                if (call.callGuest(8, 0x1a4910, 0x178f2c)) // Load__11CEditGroundFPc
                    return;
            }
        L178f2c:
            r[4].ud[0] = sx(world().editGround);
            if (call.callGuest(8, 0x1a2c10, 0x178f38)) // MakePartsBox__11CEditGroundFv
                return;
        L178f38:
            r[3] = {};
            goto L178f54;
            for (;;)
            {
            L178f44:
                r[2].ud[0] = sx(0xffffffff);
                half(call, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[17].ud[0] = sx(r[17].uw[0] + 0x2);
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L178f54:
                r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x178f44))
                    return;
            }
        L178f60:
            if (call.callGuest(8, 0x17ddb0, 0x178f68)) // EditPartsObjectOnOff__Fv
                return;
        }
    L178f68:
        r[4].ud[0] = sx(world().editGround);
        if (call.callGuest(8, 0x1a59b0, 0x178f74)) // RemakeGrid__11CEditGroundFv
            return;
    L178f74:
        world().gameMode = 0;
        if (call.callGuest(8, 0x169fd0, 0x178f80)) // EdMoveCharaInit__Fv
            return;
    L178f80:
        world().edExitDelay = 0;
        world().edFadeFrames = 0;
        w.edReady = 1;
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(dataBuffer(call.ram).used);
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(dataBuffer(call.ram).base + r[3].uw[0]);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(dataBuffer(call.ram).size);
        r[17].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[1].ud[0] = 0x40000;
        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[1].ud[0] | 0xf970) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a9f0;
            if (call.callGuest(8, 0x104698, 0x178fd8))
                return;
        }
    L178fd8:
        r[3].ud[0] = r[16].ud[0] & 0x3f;
        if (sd(r[16].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x40);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x40u - r[3].uw[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) << 4);
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        }
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).base = r[16].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] - 0x4);
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edNPCBuffer(call.ram).used = 0;
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).base = r[16].uw[0];
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).used = 0;
        r[1].ud[0] = 0x1d20000;
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1) << 4);
        world().edVillagerPick = (edNPCBuffer(call.ram).base + (edNPCBuffer(call.ram).used << 4)) + r[2].uw[0];
        r[2].ud[0] = sx(world().edVillagerPick);
        r[3].ud[0] = r[2].ud[0] & 0x3f;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x40);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x40u - r[3].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) << 4);
            r[2].ud[0] = sx(world().edVillagerPick);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            world().edVillagerPick = r[2].uw[0];
        }
        r[4].ud[0] = sx(world().editMapList);
        if (call.callGuest(8, 0x185320, 0x1790b4)) // EdCreateVillagerTable__FP13EDIT_MAP_INFO
            return;
    L1790b4:
        if (call.callGuest(8, 0x1852b0, 0x1790bc)) // EdInitVillagerControl__Fv
            return;
    L1790bc:
        f[12] = world().editNowTime;
        r[4].ud[0] = sx(world().editMapList);
        if (call.callGuest(8, 0x1854c0, 0x1790cc)) // EdInitVillagerTable__FfP13EDIT_MAP_INFO
            return;
    L1790cc:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29aa08;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29aa18;
        r[2].ud[0] = 0x1d40000;
        r[6].ud[0] = 0x1d3a060;
        if (call.callGuest(8, 0x181480, 0x1790ec)) // EdLoadMainChara__FPcPcP14CDataAlloc2_1_
            return;
    L1790ec:
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x2693a0;
        r[3].ud[0] = sx(call.sp() + 0x190);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x2693b0;
        r[3].ud[0] = sx(call.sp() + 0x1a0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 1;
        world().gameMode = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x1b0);
        if (call.callGuest(8, 0x189820, 0x179128)) // EdGetFadeColor__FPf
            return;
    L179128:
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1b0);
        if (call.callGuest(8, 0x1110b0, 0x179134)) // fptosi
            return;
    L179134:
        f[0] = r[2].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1b4);
        if (call.callGuest(8, 0x1110b0, 0x17914c)) // fptosi
            return;
    L17914c:
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1b8);
        if (call.callGuest(8, 0x1110b0, 0x179164)) // fptosi
            return;
    L179164:
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[4].ud[0] = 0x80;
        f[12] = f[21];
        f[13] = f[20];
        if (call.callGuest(8, 0x189710, 0x179184))
            return;
    L179184:
        r[4].ud[0] = sx(world().edChara);
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x17919c))
            return;
    L17919c:
        r[4].ud[0] = sx(world().edChara);
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x1791b4))
            return;
    L1791b4:
        f[1] = word(call, call.sp() + 0x1a4);
        f[0] = gpWord(call, -0x7ed8);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1791d8;
        }
        f[0] = gpWord(call, -0x7ea8);
        f[12] = bozo::fsub(call.ctx, f[12], f[0]);
    L1791d8:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        if (call.callGuest(8, 0x124b30, 0x1791e8)) // SetAngleSoon__13CCameraFollowFf
            return;
    L1791e8:
        f[1] = 0x41600000;
        f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x194);
        f[13] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x190);
        f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x198);
        if (call.callGuest(8, 0x124ae0, 0x179210))
            return;
    L179210:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d34540;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1247d0, 0x179224))
            return;
    L179224:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a080;
        r[5].ud[0] = 0x800;
        if (call.callGuest(8, 0x1278a0, 0x179238))
            return;
    L179238:
        w.edEffectBuffer = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
        r[5].ud[0] = sx(w.edEffectBuffer);
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x164b20, 0x179250)) // Initialize__12CEffectGroupFP7CEffecti
            return;
    L179250:
        r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
        if (call.callGuest(8, 0x164ac0, 0x17925c)) // Clear__12CEffectGroupFv
            return;
    L17925c:
        if (call.callGuest(8, 0x1781d0, 0x179264)) // EdInitMesParam__Fv
            return;
    L179264:
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).fontTexture = r[2].uw[0];
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).glyphBuf = 0x1cf8b40;
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).glyphBuf = 0x1cf8c40;
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edMesBuffer(call.ram).used << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMesBuffer(call.ram).base);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x200);
        if (call.callGuest(8, 0x1777d0, 0x1792bc)) // GetEditDataDir__FPc
            return;
    L1792bc:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        if (call.callGuest(8, 0x1777d0, 0x1792c8)) // GetEditDataDir__FPc
            return;
    L1792c8:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d1b4e0;
        if (call.callGuest(8, 0x1052f0, 0x1792dc)) // strcat
            return;
    L1792dc:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29aa28;
        if (call.callGuest(8, 0x1052f0, 0x1792f0)) // strcat
            return;
    L1792f0:
        r[4].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x177790, 0x1792fc)) // GetLanguageName__FPc
            return;
    L1792fc:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[5].ud[0] = sx(call.sp() + 0x240);
        if (call.callGuest(8, 0x1052f0, 0x17930c)) // strcat
            return;
    L17930c:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29aa30;
        if (call.callGuest(8, 0x1052f0, 0x179320)) // strcat
            return;
    L179320:
        r[4].ud[0] = sx(call.sp() + 0x200);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29aa38;
        if (call.callGuest(8, 0x1052f0, 0x179334)) // strcat
            return;
    L179334:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x29c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x17934c)) // LoadFile2__FPcPvPii
            return;
    L17934c:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x200);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x29c);
            r[7] = {};
            if (call.callGuest(8, 0x13f3d0, 0x17936c)) // LoadFile2__FPcPvPii
                return;
        L17936c:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29aa50;
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x29c);
                if (call.callGuest(8, 0x13f360, 0x17938c)) // LoadFile__FPcPvPi
                    return;
            }
        }
    L17938c:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x29c)) >> 4) + 0x1);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        if (call.callGuest(8, 0x1278a0, 0x1793a8))
            return;
    L1793a8:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b550;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1793bc)) // SetBuff__6ClsMesFPs
            return;
    L1793bc:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        if (call.callGuest(8, 0x127980, 0x1793cc)) // Align64__14CDataAlloc2_1_Fv
            return;
    L1793cc:
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edMesBuffer(call.ram).used << 4);
        r[1].ud[0] = 0x1d20000;
        r[16].ud[0] = sx(edMesBuffer(call.ram).base + r[3].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29aa70;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x29c);
        if (call.callGuest(8, 0x13f360, 0x1793fc)) // LoadFile__FPcPvPi
            return;
    L1793fc:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x29c)) >> 4) + 0x1);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        if (call.callGuest(8, 0x1278a0, 0x179418))
            return;
    L179418:
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).glyphBuf = 0x1cf8b40;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).fontTexture = 0x1a;
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d22c10;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x179448)) // SetBuff__6ClsMesFPs
            return;
    L179448:
        r[2].ud[0] = sb(w.edMessageBuilt);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3a090;
            if (call.callGuest(8, 0x14d7c0, 0x179464)) // __ct__6ClsMesFv
                return;
        L179464:
            r[2].ud[0] = 1;
            w.edMessageBuilt = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[1].ud[0] = 0x1d40000;
        nameMes(call.ram).balloon = 0;
        r[1].ud[0] = 0x1d40000;
        nameMes(call.ram).fitToText = 1;
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = 0x1d3a090;
        r[5] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[6].ud[0] = 0x1cf8d40;
        if (call.callGuest(8, 0x20eb80, 0x17949c))
            return;
    L17949c:
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).fontTexture = 0x1a;
        r[2].ud[0] = 0x1d00000;
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).glyphBuf = 0x1cf8d40;
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d21450;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1794cc)) // SetBuff__6ClsMesFPs
            return;
    L1794cc:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        if (call.callGuest(8, 0x127980, 0x1794dc)) // Align64__14CDataAlloc2_1_Fv
            return;
    L1794dc:
        r[1].ud[0] = 0x1d20000;
        r[1].ud[0] = 0x1d20000;
        r[16].ud[0] = sx(edMesBuffer(call.ram).base + (edMesBuffer(call.ram).used << 4));
        r[2].ud[0] = 0x270000;
        r[5].ud[0] = 0x2693c0;
        r[4].ud[0] = sx(call.sp() + 0x250);
        r[3].ud[0] = 4;
        for (;;)
        {
        L179504:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x179504))
                return;
        }
        r[6].ud[0] = sx(world().languageCode);
        if (sd(r[6].ud[0]) > 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x250);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29aa90;
            if (call.callGuest(8, 0x105058, 0x179540))
                return;
        }
    L179540:
        r[4].ud[0] = sx(call.sp() + 0x250);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29aa30;
        if (call.callGuest(8, 0x1052f0, 0x179554)) // strcat
            return;
    L179554:
        r[4].ud[0] = sx(call.sp() + 0x250);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x29c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x17956c)) // LoadFile2__FPcPvPii
            return;
    L17956c:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29aab0;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x29c);
            if (call.callGuest(8, 0x13f360, 0x17958c)) // LoadFile__FPcPvPi
                return;
        }
    L17958c:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x29c)) >> 4) + 0x1);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b390;
        if (call.callGuest(8, 0x1278a0, 0x1795a8))
            return;
    L1795a8:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b550;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da30, 0x1795bc)) // SetBuff_system__6ClsMesFPs
            return;
    L1795bc:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1e4d0;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da30, 0x1795d0)) // SetBuff_system__6ClsMesFPs
            return;
    L1795d0:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d21450;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da30, 0x1795e4)) // SetBuff_system__6ClsMesFPs
            return;
    L1795e4:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d22c10;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da30, 0x1795f8)) // SetBuff_system__6ClsMesFPs
            return;
    L1795f8:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x17960c)) // SetBuff_system__6ClsMesFPs
            return;
    L17960c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x179620)) // SetBuff_system__6ClsMesFPs
            return;
    L179620:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x179634)) // SetBuff_system__6ClsMesFPs
            return;
    L179634:
        if (call.callGuest(8, 0x1735e0, 0x17963c))
            return;
    L17963c:
        r[4].ud[0] = sx(w.edIbox1Model);
        r[5].ud[0] = sx(world().edIbox0Model);
        if (call.callGuest(8, 0x173aa0, 0x17964c))
            return;
    L17964c:
        world().editExitLoop = 0;
        world().edFrames = 0;
        world().edFramesSinceJump = 0;
        r[3].ud[0] = 1;
        world().soundOffCount = r[3].uw[0];
        w.edBlackFrame = 0;
        world().gotoDungeon = 0;
        world().edEventLock = 0;
        world().gotoMenu = 0;
        world().drawNpcCursor = 0;
        world().edDrawSwitches[0] = 0;
        world().edDrawSwitches[1] = 0;
        world().edDrawSwitches[2] = r[3].uw[0];
        world().edDrawSwitches[3] = 0;
        world().edDrawSwitches[4] = r[3].uw[0];
        world().edFadeEventPending = 0;
        r[2].ud[0] = sx(0xffffffff);
        w.edFadePriority = static_cast<int32_t>(r[2].uw[0]);
        world().edStopDay = 0;
        world().startEvent = r[2].uw[0];
        world().startSystemEvent = r[2].uw[0];
        world().edViewTimer = 0;
        world().edBeforeInBgm = r[2].uw[0];
        w.edDrawOff = 0;
        w.edMapFlag[0] = 0;
        w.edMapFlag[1] = 0;
        w.edThunder = r[3].uw[0];
        w.edPaused = 0;
        w.edEventFlag4 = 0;
        if (call.callGuest(8, 0x173ed0, 0x1796c8))
            return;
    L1796c8:
        r[4].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x172cd0, 0x1796d4))
            return;
    L1796d4:
        r[4].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1bb920, 0x1796e0))
            return;
    L1796e0:
        if (call.callGuest(8, 0x168100, 0x1796e8))
            return;
    L1796e8:
        if (call.callGuest(8, 0x172350, 0x1796f0))
            return;
    L1796f0:
        if (call.callGuest(8, 0x17d030, 0x1796f8))
            return;
    L1796f8:
        if (call.callGuest(8, 0x177e20, 0x179700)) // InitWorkBuffer__Fv
            return;
    L179700:
        r[4].ud[0] = sx(world().startEventNo);
        if (sd(r[4].ud[0]) < 0)
        {
            r[4].ud[0] = 0x80;
            r[5] = {};
            if (call.callGuest(8, 0x1779f0, 0x17971c))
                return;
        L17971c:
        }
        else
        {
            r[5] = {};
            if (call.callGuest(8, 0x1779f0, 0x179730))
                return;
        }
    L179730:
        r[2].ud[0] = sx(0xffffffff);
        world().startEventNo = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x179744))
            return;
    L179744:
        DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0]) = static_cast<uint8_t>(0);
        r[2].ud[0] = sb(w.edInitOnceSet);
        if (r[2].ud[0] == 0)
        {
            w.edInitOnce = 0;
            r[2].ud[0] = 1;
            w.edInitOnceSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(w.edInitOnce);
        if (r[2].ud[0] == 0)
        {
            w.edDebugCamera = 0;
            world().edDebugMove = 0;
        }
        w.edInitOnce = 1;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dabc10;
        if (call.callGuest(8, 0x235720, 0x17978c)) // CheckItemVolume__13CMenuItemStepFv
            return;
    L17978c:
        r[2] = {};
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x2a0, saves);
    }
    DC_RESUMES(0x178380, 0x1783b8, 0x1783c4, 0x1783d0, 0x1783dc, 0x1783ec, 0x1783fc, 0x178430, 0x178468, 0x178488,
               0x1784b0, 0x1784d8, 0x1784f0, 0x178508, 0x178518, 0x17852c, 0x178540, 0x178554, 0x178568, 0x178580,
               0x178594, 0x1785a8, 0x1785bc, 0x1785d4, 0x17862c, 0x178648, 0x178658, 0x178678, 0x178690, 0x1786a4,
               0x1786b8, 0x1786d0, 0x1786e0, 0x178700, 0x178718, 0x178728, 0x178748, 0x178760, 0x178770, 0x178790,
               0x1787a8, 0x1787b8, 0x1787d8, 0x178804, 0x178810, 0x178824, 0x178838, 0x178850, 0x178874, 0x178894,
               0x1788ac, 0x1788c8, 0x1789fc, 0x178a34, 0x178a44, 0x178a60, 0x178a6c, 0x178a80, 0x178a88, 0x178aa0,
               0x178ab4, 0x178ac4, 0x178acc, 0x178bd4, 0x178be4, 0x178bf8, 0x178c34, 0x178c48, 0x178c60, 0x178c80,
               0x178c98, 0x178cb8, 0x178cd0, 0x178ce0, 0x178ce8, 0x178cfc, 0x178d14, 0x178d94, 0x178dc4, 0x178dd8,
               0x178dec, 0x178e04, 0x178e50, 0x178e5c, 0x178e14, 0x178e98, 0x178ee4, 0x178f10, 0x178f2c, 0x178f38,
               0x178f44, 0x178f68, 0x178f74, 0x178f80, 0x178fd8, 0x1790b4, 0x1790bc, 0x1790cc, 0x1790ec, 0x179128,
               0x179134, 0x17914c, 0x179164, 0x179184, 0x17919c, 0x1791b4, 0x1791e8, 0x179210, 0x179224, 0x179238,
               0x179250, 0x17925c, 0x179264, 0x1792bc, 0x1792c8, 0x1792dc, 0x1792f0, 0x1792fc, 0x17930c, 0x179320,
               0x179334, 0x17934c, 0x17936c, 0x17938c, 0x1793a8, 0x1793bc, 0x1793cc, 0x1793fc, 0x179418, 0x179448,
               0x179464, 0x17949c, 0x1794cc, 0x1794dc, 0x179504, 0x179540, 0x179554, 0x17956c, 0x17958c, 0x1795a8,
               0x1795bc, 0x1795d0, 0x1795e4, 0x1795f8, 0x17960c, 0x179620, 0x179634, 0x17963c, 0x17964c, 0x1796c8,
               0x1796d4, 0x1796e0, 0x1796e8, 0x1796f0, 0x1796f8, 0x179700, 0x17971c, 0x179730, 0x179744, 0x17978c);
    DC_WAITS(0x178380);

    // void LoadGroundData(): the town's ground: the map's pack (readBuffer, kept: edGroundPack) from the edit data's
    // directory (GetEditDataDir, LoadPackFile), CEditGround initialised, the skies' and suns' models, sky 5's frame
    // (its name at the ground's + 0x1FD0: EdLoadFile, LoadMDSFile; edSky5Frame, EdSetLightParam's frame), the areas
    // (edAreas, 0x60 bytes each: SetMapInfo, SetSize, SetOffset, the grid's frame), the water (CWater: size, vertices,
    // colour, parameters), the villagers' texture animations (edVillagers, CCharacter, 0x11B0 bytes each), the parts
    // (CEditPartsInfo, CMapParts::Initialize, LoadObjectParts), the PTS file (edPtsBuffer: its name from 0x1D1B350 +
    // 16 x 0x1D1B358, LoadFile2, 0 when missing; LoadPTS), the object animations (InitObjAnime). It waits on the
    // loading screen (wait_now_loading_vsync): DC_WAITS.
    DC_ROUTINE(0x1815e0, "LoadGroundData__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x181620: goto L181620;
        case 0x181634: goto L181634;
        case 0x181648: goto L181648;
        case 0x181650: goto L181650;
        case 0x18169c: goto L18169c;
        case 0x1816e8: goto L1816e8;
        case 0x181718: goto L181718;
        case 0x18173c: goto L18173c;
        case 0x181758: goto L181758;
        case 0x18179c: goto L18179c;
        case 0x181764: goto L181764;
        case 0x1817dc: goto L1817dc;
        case 0x181800: goto L181800;
        case 0x18181c: goto L18181c;
        case 0x181834: goto L181834;
        case 0x181844: goto L181844;
        case 0x181864: goto L181864;
        case 0x181878: goto L181878;
        case 0x1816c8: goto L1816c8;
        case 0x1818ac: goto L1818ac;
        case 0x1818bc: goto L1818bc;
        case 0x1818e8: goto L1818e8;
        case 0x181904: goto L181904;
        case 0x18195c: goto L18195c;
        case 0x18198c: goto L18198c;
        case 0x1819ac: goto L1819ac;
        case 0x1819ec: goto L1819ec;
        case 0x181a0c: goto L181a0c;
        case 0x181a20: goto L181a20;
        case 0x181a2c: goto L181a2c;
        case 0x181a44: goto L181a44;
        case 0x181a5c: goto L181a5c;
        case 0x181910: goto L181910;
        case 0x181aa0: goto L181aa0;
        case 0x181ac4: goto L181ac4;
        case 0x181ae4: goto L181ae4;
        case 0x181b08: goto L181b08;
        case 0x181b28: goto L181b28;
        case 0x181b4c: goto L181b4c;
        case 0x181bb0: goto L181bb0;
        case 0x181c04: goto L181c04;
        case 0x181c1c: goto L181c1c;
        case 0x181c3c: goto L181c3c;
        case 0x181c78: goto L181c78;
        case 0x181c9c: goto L181c9c;
        case 0x181cc0: goto L181cc0;
        case 0x181bbc: goto L181bbc;
        case 0x181cf8: goto L181cf8;
        case 0x181d08: goto L181d08;
        case 0x181d20: goto L181d20;
        case 0x181d6c: goto L181d6c;
        case 0x181d64: goto L181d64;
        case 0x181d88: goto L181d88;
        case 0x181d90: goto L181d90;
        case 0x181dfc: goto L181dfc;
        case 0x181ea0: goto L181ea0;
        case 0x181eb0: goto L181eb0;
        case 0x181eec: goto L181eec;
        case 0x181ecc: goto L181ecc;
        case 0x181f3c: goto L181f3c;
        case 0x181f4c: goto L181f4c;
        case 0x181f84: goto L181f84;
        case 0x181f98: goto L181f98;
        case 0x181fbc: goto L181fbc;
        case 0x181fdc: goto L181fdc;
        case 0x18201c: goto L18201c;
        case 0x18203c: goto L18203c;
        case 0x182064: goto L182064;
        case 0x182098: goto L182098;
        case 0x1820d8: goto L1820d8;
        case 0x1820f8: goto L1820f8;
        case 0x181e28: goto L181e28;
        case 0x182244: goto L182244;
        case 0x18225c: goto L18225c;
        case 0x182268: goto L182268;
        case 0x1822b4: goto L1822b4;
        case 0x182298: goto L182298;
        case 0x1822e0: goto L1822e0;
        case 0x1822f0: goto L1822f0;
        case 0x18230c: goto L18230c;
        case 0x182328: goto L182328;
        case 0x182344: goto L182344;
        case 0x18211c: goto L18211c;
        default: break;
        }
        call.open(0xc90, saves);
        r[2].ud[0] = sx(world().readBuffer);
        w.edGroundPack = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1777d0, 0x181620)) // GetEditDataDir
            return;
    L181620:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29afc8;
        if (call.callGuest(8, 0x1052f0, 0x181634)) // strcat
            return;
    L181634:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(w.edGroundPack);
        r[6] = {};
        if (call.callGuest(8, 0x13f6a0, 0x181648)) // LoadPackFile
            return;
    L181648:
        if (call.callGuest(8, 0x153f70, 0x181650)) // wait_now_loading_vsync
            return;
    L181650:
        r[3].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xa260;
        r[22].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xea60;
        DC_MEMBER(LoadGroundDataFrame, effects, call.ram, call.sp() + 0xa0) = r[3].uw[0] + r[1].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x2260;
        DC_MEMBER(LoadGroundDataFrame, timers, call.ram, call.sp() + 0xb0) = r[3].uw[0] + r[1].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x3260;
        r[2].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        DC_MEMBER(LoadGroundDataFrame, eventPoints, call.ram, call.sp() + 0xc0) = r[2].uw[0];
        r[4].ud[0] = sx(world().editGround);
        if (call.callGuest(8, 0x1a5800, 0x18169c)) // CEditGround::Initialize
            return;
    L18169c:
        DC_FIELD(CEditGround, town, call.ram, world().editGround) = world().edNowMap;
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x269880;
        r[3].ud[0] = sx(call.sp() + 0x110);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[20] = {};
        goto L181880;
        for (;;)
        {
        L1816c8:
            r[18].ud[0] = sx(r[20].uw[0] << 2);
            r[2].ud[0] = 0x1d30000;
            r[2].ud[0] = 0x1d35730;
            r[17].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            DC_ELEMENT(EdSkyFrames, skies, call.ram, r[17].uw[0]) = 0;
            r[4].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x127d40, 0x1816e8)) // C::__ct
                return;
        L1816e8:
            DC_MEMBER(FrameAttributes, zWrite, call.ram, call.sp() + 0x174) = static_cast<uint8_t>(0);
            r[16].ud[0] = sx(((r[20].uw[0] << 5) - r[20].uw[0]) << 3);
            r[3].ud[0] = sx(r[16].uw[0] + world().editMapList);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(EditSkyInfo, name, call.ram, r[3].uw[0] + 0x1bf0)));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[3].uw[0] + 0x1bf0);
                if (call.callGuest(8, 0x177610, 0x181718)) // EdLoadFile
                    return;
            L181718:
                r[19] = r[2];
                r[4] = r[19];
                r[2].ud[0] = 0x1d40000;
                r[5].ud[0] = 0x1d3a050;
                r[6] = {};
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x18173c)) // LoadMDSFile
                    return;
            L18173c:
                DC_ELEMENT(EdSkyFrames, skies, call.ram, r[17].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(DC_ELEMENT(EdSkyFrames, skies, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x1000;
                if (call.callGuest(8, 0x128b50, 0x181758)) // C::SetAttr
                    return;
            L181758:
                r[19] = {};
                goto L1817a0;
                for (;;)
                {
                L181764:
                    r[2].ud[0] = sx((r[19].uw[0] << 1) + (r[16].uw[0] + world().editMapList));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(EditSkyInfo, objAnimes, call.ram, r[2].uw[0] + 0x1c88)));
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(((r[3].uw[0] << 3) + r[3].uw[0]) << 4);
                        r[5].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(DC_ELEMENT(EdSkyFrames, skies, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x165d00, 0x18179c)) // InitObjAnime
                            return;
                    }
                L18179c:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L1817a0:
                    r[2].ud[0] = sd(r[19].ud[0]) < 8 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x181764))
                        return;
                }
            }
            r[2].ud[0] = 0x1d30000;
            r[17].ud[0] = sx(0x1d35740u + r[18].uw[0]);
            DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]) = 0;
            r[3].ud[0] = sx(r[16].uw[0] + world().editMapList);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(EditSkyInfo, name, call.ram, r[3].uw[0] + 0x20c8)));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[3].uw[0] + 0x20c8);
                if (call.callGuest(8, 0x177610, 0x1817dc)) // EdLoadFile
                    return;
            L1817dc:
                r[19] = r[2];
                r[4] = r[19];
                r[2].ud[0] = 0x1d40000;
                r[5].ud[0] = 0x1d3a050;
                r[6] = {};
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x181800)) // LoadMDSFile
                    return;
            L181800:
                DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x1000;
                if (call.callGuest(8, 0x128b50, 0x18181c)) // C::SetAttr
                    return;
            }
        L18181c:
            r[2].ud[0] = sx(DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x180);
                if (call.callGuest(8, 0x1218a8, 0x181834)) // sceVu0UnitMatrix
                    return;
            L181834:
                r[4].ud[0] = sx(DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x180);
                if (call.callGuest(8, 0x128560, 0x181844)) // C::SetTransMatrix
                    return;
            L181844:
                r[2].ud[0] = 0x3f000000;
                f[12] = r[2].uw[0];
                f[14] = 0;
                f[13] = f[14];
                r[4].ud[0] = sx(DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]));
                if (call.callGuest(8, 0x128dc0, 0x181864)) // CFrame::SetRotation
                    return;
            L181864:
                r[2].ud[0] = sx(r[18].uw[0] + call.sp());
                r[4].ud[0] = sx(DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x110));
                if (call.callGuest(8, 0x128700, 0x181878)) // CFrame::SearchFrame
                    return;
            L181878:
                DC_ELEMENT(EdSkyFrames, suns, call.ram, r[17].uw[0]) = r[2].uw[0];
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L181880:
            r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1816c8))
                return;
        }
        w.edSky5Frame = 0;
        r[2].ud[0] = sx(world().editMapList);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1fd0);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(EditMapInfo, skies[4].name, call.ram, r[2].uw[0])));
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x177610, 0x1818ac)) // EdLoadFile
                return;
        L1818ac:
            r[19] = r[2];
            r[4].ud[0] = sx(call.sp() + 0x1c0);
            if (call.callGuest(8, 0x127d40, 0x1818bc)) // C::__ct
                return;
        L1818bc:
            DC_MEMBER(FrameAttributes, zWrite, call.ram, call.sp() + 0x214) = static_cast<uint8_t>(0);
            DC_MEMBER(FrameAttributes, ownLight, call.ram, call.sp() + 0x1d4) = static_cast<uint8_t>(1);
            r[4] = r[19];
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3a050;
            r[6].ud[0] = 6;
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x1818e8)) // LoadMDSFile
                return;
        L1818e8:
            w.edSky5Frame = r[2].uw[0];
            r[4].ud[0] = sx(w.edSky5Frame);
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x1200;
            if (call.callGuest(8, 0x128b50, 0x181904)) // C::SetAttr
                return;
        }
    L181904:
        r[16] = {};
        goto L181a74;
        for (;;)
        {
        L181910:
            r[3].ud[0] = sx(((((r[16].uw[0] << 1) + r[16].uw[0]) << 3) - r[16].uw[0]) << 2);
            r[17].ud[0] = sx(((world().editMapList + r[3].uw[0]) + 0x5ba8) + 0x7ff8);
            r[20].ud[0] = sx(r[16].uw[0] << 2);
            DC_ELEMENT(CEditGround, areas, call.ram, (r[20].uw[0] + world().editGround) + 0x4) = 0;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(EditAreaInfo, gridName, call.ram, r[17].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x177610, 0x18195c)) // EdLoadFile
                    return;
            L18195c:
                r[19] = r[2];
                r[18].ud[0] = sx(((((r[16].uw[0] << 7) + r[16].uw[0]) << 1) + r[16].uw[0]) << 5);
                r[2].ud[0] = sx(w.edAreas);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[5].ud[0] = sx(world().edNowMap);
                r[6] = r[16];
                if (call.callGuest(8, 0x1700e0, 0x18198c)) // CEditArea::SetMapInfo
                    return;
            L18198c:
                r[2].ud[0] = sx(w.edAreas);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[5].ud[0] = sx(DC_MEMBER(EditAreaInfo, width, call.ram, r[17].uw[0] + 0x40));
                r[6].ud[0] = sx(DC_MEMBER(EditAreaInfo, depth, call.ram, r[17].uw[0] + 0x44));
                f[12] = DC_MEMBER(EditAreaInfo, cellW, call.ram, r[17].uw[0] + 0x48);
                f[13] = DC_MEMBER(EditAreaInfo, cellD, call.ram, r[17].uw[0] + 0x4c);
                if (call.callGuest(8, 0x16d860, 0x1819ac)) // CEditArea::SetSize
                    return;
            L1819ac:
                f[2] = gpWord(call, -0x7f34);
                f[0] = DC_MEMBER(EditAreaInfo, x, call.ram, r[17].uw[0] + 0x50);
                f[12] = bozo::fsub(call.ctx, f[0], bozo::fmul(call.ctx, f[2], bozo::ps2f::fromInt(DC_MEMBER(EditAreaInfo, width, call.ram, r[17].uw[0] + 0x40))));
                f[1] = bozo::fmul(call.ctx, f[2], bozo::ps2f::fromInt(DC_MEMBER(EditAreaInfo, depth, call.ram, r[17].uw[0] + 0x44)));
                f[0] = DC_MEMBER(EditAreaInfo, z, call.ram, r[17].uw[0] + 0x58);
                f[14] = bozo::fsub(call.ctx, f[0], f[1]);
                r[2].ud[0] = sx(w.edAreas);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                f[13] = DC_MEMBER(EditAreaInfo, y, call.ram, r[17].uw[0] + 0x54);
                if (call.callGuest(8, 0x170130, 0x1819ec)) // CEditArea::SetOffset
                    return;
            L1819ec:
                r[4] = r[19];
                r[2].ud[0] = 0x1d40000;
                r[5].ud[0] = 0x1d3a050;
                r[6].ud[0] = 6;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x181a0c)) // LoadMDSFile
                    return;
            L181a0c:
                r[3].ud[0] = sx(w.edAreas);
                r[4].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[5] = r[2];
                if (call.callGuest(8, 0x170110, 0x181a20)) // CEditArea::SetGridFrame
                    return;
            L181a20:
                r[4].ud[0] = sx(call.sp() + 0x220);
                if (call.callGuest(8, 0x127d40, 0x181a2c)) // C::__ct
                    return;
            L181a2c:
                DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x22c) = static_cast<uint8_t>(1);
                r[2].ud[0] = sx(w.edAreas);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                if (call.callGuest(8, 0x170120, 0x181a44)) // CEditArea::GetGridFrame
                    return;
            L181a44:
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x220);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x128b50, 0x181a5c)) // C::SetAttr
                    return;
            L181a5c:
                r[3].ud[0] = sx(w.edAreas + r[18].uw[0]);
                r[2].ud[0] = sx(r[20].uw[0] + world().editGround);
                DC_ELEMENT(CEditGround, areas, call.ram, r[2].uw[0] + 0x4) = r[3].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L181a74:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x181910))
                return;
        }
        r[2].ud[0] = sx(world().mapNo);
        r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29afd0;
            if (call.callGuest(8, 0x177610, 0x181aa0)) // EdLoadFile
                return;
        L181aa0:
            r[19] = r[2];
            r[4] = r[19];
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3a050;
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x181ac4)) // LoadMDSFile
                return;
        L181ac4:
            r[3].ud[0] = sx(world().editGround);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, groundModel0, call.ram, r[1].uw[0] + 0x74c) = r[2].uw[0];
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29aff0;
            if (call.callGuest(8, 0x177610, 0x181ae4)) // EdLoadFile
                return;
        L181ae4:
            r[19] = r[2];
            r[4] = r[19];
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3a050;
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x181b08)) // LoadMDSFile
                return;
        L181b08:
            r[3].ud[0] = sx(world().editGround);
            r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, groundModel1, call.ram, r[1].uw[0] + 0x750) = r[2].uw[0];
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b010;
            if (call.callGuest(8, 0x177610, 0x181b28)) // EdLoadFile
                return;
        L181b28:
            r[19] = r[2];
            r[4] = r[19];
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3a050;
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x181b4c)) // LoadMDSFile
                return;
        L181b4c:
            r[1].ud[0] = sx(world().editGround + 0x20000u);
            DC_MEMBER(CEditGround, groundModel2, call.ram, r[1].uw[0] + 0x754) = r[2].uw[0];
            r[3].ud[0] = 2;
            r[2].ud[0] = sx(world().editGround);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, groundModelState, call.ram, r[1].uw[0] + 0x744) = r[3].uw[0];
        }
        else
        {
            r[1].ud[0] = sx(world().editGround + 0x20000u);
            DC_MEMBER(CEditGround, groundModel0, call.ram, r[1].uw[0] + 0x74c) = 0;
            r[1].ud[0] = sx(world().editGround + 0x20000u);
            DC_MEMBER(CEditGround, groundModel1, call.ram, r[1].uw[0] + 0x750) = 0;
            r[2].ud[0] = sx(world().editGround);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, groundModel2, call.ram, r[1].uw[0] + 0x754) = 0;
        }
        if (call.callGuest(8, 0x153f70, 0x181bb0)) // wait_now_loading_vsync
            return;
    L181bb0:
        r[16] = {};
        goto L181cc4;
        for (;;)
        {
        L181bbc:
            r[3].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x7b40;
            r[17].ud[0] = sx((world().editMapList + r[3].uw[0]) + r[1].uw[0]);
            r[2].ud[0] = 0x11b0;
            r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(w.edVillagers);
            r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x181c04))
                return;
        L181c04:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(MotionPartInfo, name, call.ram, r[17].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x177610, 0x181c1c)) // EdLoadFile
                    return;
            L181c1c:
                r[19] = r[2];
                r[4].ud[0] = sx(w.edVillagers + r[18].uw[0]);
                r[2].ud[0] = 0x1d30000;
                r[5].ud[0] = 0x1d35e50;
                r[6].ud[0] = 0x40;
                if (call.callGuest(8, 0x137ff0, 0x181c3c)) // CCharacter::InitializeTexAnime
                    return;
            L181c3c:
                r[4].ud[0] = sx(w.edVillagers + r[18].uw[0]);
                r[8].ud[0] = sx(r[16].uw[0] + 0x1b);
                r[5] = r[19];
                r[2].ud[0] = 0x2a0000;
                r[6].ud[0] = 0x29aa18;
                r[2].ud[0] = 0x1d40000;
                r[7].ud[0] = 0x1d3a050;
                r[2].ud[0] = 0x1d40000;
                r[9].ud[0] = 0x1d3a050;
                r[10] = {};
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData2, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xbc));
                if (call.callGuest(8, r[25].uw[0], 0x181c78))
                    return;
            L181c78:
                r[2].ud[0] = sx(w.edVillagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                f[12] = DC_MEMBER(MotionPartInfo, pos[0], call.ram, r[17].uw[0] + 0x40);
                f[13] = DC_MEMBER(MotionPartInfo, pos[1], call.ram, r[17].uw[0] + 0x44);
                f[14] = DC_MEMBER(MotionPartInfo, pos[2], call.ram, r[17].uw[0] + 0x48);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionXyz, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x18));
                if (call.callGuest(8, r[25].uw[0], 0x181c9c))
                    return;
            L181c9c:
                r[2].ud[0] = sx(w.edVillagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                f[12] = DC_MEMBER(MotionPartInfo, rot[0], call.ram, r[17].uw[0] + 0x4c);
                f[13] = DC_MEMBER(MotionPartInfo, rot[1], call.ram, r[17].uw[0] + 0x50);
                f[14] = DC_MEMBER(MotionPartInfo, rot[2], call.ram, r[17].uw[0] + 0x54);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x181cc0))
                    return;
            }
        L181cc0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L181cc4:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x181bbc))
                return;
        }
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edNPCBuffer(call.ram).used << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edNPCBuffer(call.ram).base + r[3].uw[0]);
        w.edPtsBuffer = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x280);
        if (call.callGuest(8, 0x1777d0, 0x181cf8)) // GetEditDataDir
            return;
    L181cf8:
        r[4].ud[0] = sx(call.sp() + 0x280);
        r[5].ud[0] = sx(world().editMapList);
        if (call.callGuest(8, 0x1052f0, 0x181d08)) // strcat
            return;
    L181d08:
        r[5].ud[0] = sx(w.edPtsBuffer);
        r[4].ud[0] = sx(call.sp() + 0x280);
        r[6].ud[0] = sx(call.sp() + 0xc8c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x181d20)) // LoadFile2
            return;
    L181d20:
        if (r[2].ud[0] == 0)
        {
            w.edPtsBuffer = 0;
            DC_MEMBER(FileSize, size, call.ram, call.sp() + 0xc8c) = 0;
        }
        r[3].ud[0] = sx(w.edPtsBuffer);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[3].uw[0] + ((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0xc8c)) >> 6) + 0x1) << 6));
            w.edGroundPack = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(world().readBuffer);
            w.edGroundPack = r[2].uw[0];
        }
        for (;;)
        {
        L181d64:
            if (call.callGuest(8, 0x153f40, 0x181d6c)) // check_now_loading
                return;
        L181d6c:
            if (r[2].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x181d64))
                return;
        }
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5].ud[0] = sx(world().edNowMap);
        if (call.callGuest(8, 0x19a570, 0x181d88)) // CEditPartsInfo::Initialize
            return;
    L181d88:
        if (call.callGuest(8, 0x182390, 0x181d90)) // LoadObjectParts
            return;
    L181d90:
        r[1].ud[0] = sx(world().editGround + 0x10000u);
        DC_MEMBER(CEditGround, partsTable, call.ram, r[1].uw[0] + 0x5f30) = w.edBuildParts;
        r[1].ud[0] = sx(world().editGround + 0x10000u);
        DC_MEMBER(CEditGround, riverParts, call.ram, r[1].uw[0] + 0x5f34) = w.edParts23;
        r[1].ud[0] = sx(world().editGround + 0x10000u);
        DC_MEMBER(CEditGround, roadParts, call.ram, r[1].uw[0] + 0x5f38) = w.edParts1;
        r[3].ud[0] = 0x1d20000;
        r[1].ud[0] = sx(world().editGround + 0x10000u);
        DC_MEMBER(CEditGround, partsInfo, call.ram, r[1].uw[0] + 0x5030) = 0x1d19bf0;
        r[4].ud[0] = 0x43f50000;
        r[3].ud[0] = sx(w.edBuildParts);
        DC_MEMBER(CMapParts, word120, call.ram, r[3].uw[0] + 0x20a0) = r[4].uw[0];
        r[16] = {};
        goto L181e14;
        for (;;)
        {
        L181dfc:
            r[3].ud[0] = sx((((r[16].uw[0] << 3) + r[16].uw[0]) << 2) + call.sp());
            DC_MEMBER(LoadGroundDataFrame, loaded[0].name[0], call.ram, r[3].uw[0] + 0x2c0) = static_cast<uint8_t>(0);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L181e14:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x181dfc))
                return;
        }
        r[17] = {};
        r[16] = {};
    L181e28:
        r[3].ud[0] = 0x2d8;
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(world().editMapList + r[4].uw[0]);
        r[18].ud[0] = sx(r[3].uw[0] + 0x25a0);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(MapPartsInfo, names[0].first, call.ram, r[3].uw[0] + 0x25a0)));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(MapPartsInfo, names[1].first, call.ram, r[18].uw[0] + 0x40)));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(MapPartsInfo, names[2].first, call.ram, r[18].uw[0] + 0x80)));
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(MapPartsInfo, names[3].first, call.ram, r[18].uw[0] + 0xc0)));
                    if (r[3].ud[0] == 0)
                        goto L182110;
                }
            }
        }
        r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
        r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
        r[2].ud[0] = sx(world().editGround + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x5f40;
        r[19].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4] = r[19];
        if (call.callGuest(8, 0x19a8c0, 0x181ea0)) // CMapParts::Initialize
            return;
    L181ea0:
        r[4].ud[0] = sx(w.edPtsBuffer);
        r[5] = r[18];
        if (call.callGuest(8, 0x13e4e0, 0x181eb0)) // SearchPTS
            return;
    L181eb0:
        r[30] = r[2];
        if (r[30].ud[0] == 0)
            goto L182078;
        r[20] = {};
        r[21] = {};
        goto L181f08;
    L181ecc:
        r[23].ud[0] = sx(((r[21].uw[0] << 3) + r[21].uw[0]) << 2);
        r[2].ud[0] = sx(r[23].uw[0] + call.sp());
        r[4] = r[18];
        r[5].ud[0] = sx(r[2].uw[0] + 0x2c0);
        if (call.callGuest(8, 0x105420, 0x181eec)) // strcmp
            return;
    L181eec:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[23].uw[0] + call.sp());
            r[20].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, loaded[0].parts, call.ram, r[2].uw[0] + 0x2e0));
        }
        else
        {
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L181f08:
            r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x181ecc))
                    return;
                goto L181ecc;
            }
        }
        r[4] = r[19];
        r[5] = r[30];
        r[6] = r[18];
        r[7] = r[22];
        r[8].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, effects, call.ram, call.sp() + 0xa0));
        r[9].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, timers, call.ram, call.sp() + 0xb0));
        r[10].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, eventPoints, call.ram, call.sp() + 0xc0));
        r[11] = r[20];
        if (call.callGuest(8, 0x1828b0, 0x181f3c)) // LoadPTS
            return;
    L181f3c:
        r[5] = r[18];
        r[4] = r[18];
        goto L181f68;
        for (;;)
        {
        L181f4c:
            r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
            r[2].ud[0] = 0x2f;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(r[5].uw[0] + 0x1);
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L181f68:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x181f4c))
                return;
        }
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b030;
        if (call.callGuest(8, 0x105420, 0x181f84)) // strcmp
            return;
    L181f84:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xbc0);
            if (call.callGuest(8, 0x127d40, 0x181f98)) // C::__ct
                return;
        L181f98:
            r[2].ud[0] = 1;
            DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0xbcc) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(CMapParts, subFrame, call.ram, r[19].uw[0] + 0x104));
            if (r[4].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b038;
                if (call.callGuest(8, 0x128700, 0x181fbc)) // CFrame::SearchFrame
                    return;
            L181fbc:
                r[4] = r[2];
            }
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0xbc0);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x128b50, 0x181fdc)) // C::SetAttr
                    return;
            }
        }
    L181fdc:
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x269890;
        r[5].ud[0] = sx(call.sp() + 0xc20);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc20) = DC_MEMBER(MapPartsInfo, pos[0], call.ram, r[18].uw[0] + 0x24c);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc24) = DC_MEMBER(MapPartsInfo, pos[1], call.ram, r[18].uw[0] + 0x250);
        f[0] = DC_MEMBER(MapPartsInfo, pos[2], call.ram, r[18].uw[0] + 0x254);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc28) = f[0];
        r[4] = r[19];
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x18201c))
            return;
    L18201c:
        r[4] = r[19];
        f[12] = DC_MEMBER(MapPartsInfo, rot[0], call.ram, r[18].uw[0] + 0x258);
        f[13] = DC_MEMBER(MapPartsInfo, rot[1], call.ram, r[18].uw[0] + 0x25c);
        f[14] = DC_MEMBER(MapPartsInfo, rot[2], call.ram, r[18].uw[0] + 0x260);
        r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationXyz, call.ram, DC_MEMBER(CMapParts, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x30));
        if (call.callGuest(8, r[25].uw[0], 0x18203c))
            return;
    L18203c:
        if (r[20].ud[0] == 0)
        {
            r[20].ud[0] = sx(((r[17].uw[0] << 3) + r[17].uw[0]) << 2);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x2c0);
            r[5] = r[18];
            if (call.callGuest(8, 0x105568, 0x182064)) // strcpy
                return;
        L182064:
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            DC_MEMBER(LoadGroundDataFrame, loaded[0].parts, call.ram, r[3].uw[0] + 0x2e0) = r[19].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            goto L1820f8;
        L182078:
            r[4] = r[19];
            r[5] = r[18];
            r[6] = r[22];
            r[7].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, effects, call.ram, call.sp() + 0xa0));
            r[8].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, timers, call.ram, call.sp() + 0xb0));
            r[9].ud[0] = sx(DC_MEMBER(LoadGroundDataFrame, eventPoints, call.ram, call.sp() + 0xc0));
            if (call.callGuest(8, 0x183010, 0x182098)) // LoadPTS
                return;
        L182098:
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2698a0;
            r[5].ud[0] = sx(call.sp() + 0xc30);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc30) = DC_MEMBER(MapPartsInfo, pos[0], call.ram, r[18].uw[0] + 0x24c);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc34) = DC_MEMBER(MapPartsInfo, pos[1], call.ram, r[18].uw[0] + 0x250);
            f[0] = DC_MEMBER(MapPartsInfo, pos[2], call.ram, r[18].uw[0] + 0x254);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc38) = f[0];
            r[4] = r[19];
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[19].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x1820d8))
                return;
        L1820d8:
            r[4] = r[19];
            f[12] = DC_MEMBER(MapPartsInfo, rot[0], call.ram, r[18].uw[0] + 0x258);
            f[13] = DC_MEMBER(MapPartsInfo, rot[1], call.ram, r[18].uw[0] + 0x25c);
            f[14] = DC_MEMBER(MapPartsInfo, rot[2], call.ram, r[18].uw[0] + 0x260);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationXyz, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[19].uw[0]) + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x1820f8))
                return;
        }
    L1820f8:
        r[3].ud[0] = sx(DC_MEMBER(MapPartsInfo, kind, call.ram, r[18].uw[0] + 0x248));
        DC_MEMBER(CMapParts, index, call.ram, r[19].uw[0] + 0xe8) = r[16].uw[0];
        DC_MEMBER(CMapParts, category, call.ram, r[19].uw[0] + 0xe4) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.checkpoint(32, 0x181e28))
            return;
        goto L181e28;
    L182110:
        r[16] = {};
        goto L182348;
    L18211c:
        r[4].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 6);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x7cd0;
        r[17].ud[0] = sx((world().editMapList + r[4].uw[0]) + r[1].uw[0]);
        r[3].ud[0] = sx(DC_MEMBER(WaterSurfaceInfo, sizeX, call.ram, r[17].uw[0] + 0x10));
        if (sd(r[3].ud[0]) > 0)
        {
            r[2].ud[0] = sx(world().editGround + (((((r[16].uw[0] << 4) - r[16].uw[0]) << 2) - r[16].uw[0]) << 4));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x5040;
            r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x50d0;
            r[19].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2698b0;
            r[3].ud[0] = sx(call.sp() + 0xc40);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc40) = DC_MEMBER(WaterSurfaceInfo, corner0.x, call.ram, r[17].uw[0] + 0x20);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc44) = DC_MEMBER(WaterSurfaceInfo, corner0.y, call.ram, r[17].uw[0] + 0x24);
            f[0] = DC_MEMBER(WaterSurfaceInfo, corner0.z, call.ram, r[17].uw[0] + 0x28);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc48) = f[0];
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2698c0;
            r[3].ud[0] = sx(call.sp() + 0xc50);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc50) = DC_MEMBER(WaterSurfaceInfo, corner1.x, call.ram, r[17].uw[0] + 0x30);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc54) = DC_MEMBER(WaterSurfaceInfo, corner0.y, call.ram, r[17].uw[0] + 0x24);
            f[0] = DC_MEMBER(WaterSurfaceInfo, corner0.z, call.ram, r[17].uw[0] + 0x28);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc58) = f[0];
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2698d0;
            r[3].ud[0] = sx(call.sp() + 0xc60);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc60) = DC_MEMBER(WaterSurfaceInfo, corner0.x, call.ram, r[17].uw[0] + 0x20);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc64) = DC_MEMBER(WaterSurfaceInfo, corner0.y, call.ram, r[17].uw[0] + 0x24);
            f[0] = DC_MEMBER(WaterSurfaceInfo, corner1.z, call.ram, r[17].uw[0] + 0x38);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc68) = f[0];
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2698e0;
            r[3].ud[0] = sx(call.sp() + 0xc70);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc70) = DC_MEMBER(WaterSurfaceInfo, corner1.x, call.ram, r[17].uw[0] + 0x30);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc74) = DC_MEMBER(WaterSurfaceInfo, corner0.y, call.ram, r[17].uw[0] + 0x24);
            f[0] = DC_MEMBER(WaterSurfaceInfo, corner1.z, call.ram, r[17].uw[0] + 0x38);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc78) = f[0];
            r[2].ud[0] = 1;
            DC_FIELD(CGroundWater, on, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[4] = r[18];
            r[5] = r[17];
            if (call.callGuest(8, 0x105568, 0x182244)) // strcpy
                return;
        L182244:
            r[2].ud[0] = sx(DC_MEMBER(WaterSurfaceInfo, partsNo, call.ram, r[17].uw[0] + 0x18));
            DC_FIELD(CGroundWater, partsNo, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[18].uw[0] + 0x40);
            r[5].ud[0] = sx(r[17].uw[0] + 0x40);
            if (call.callGuest(8, 0x121830, 0x18225c)) // sceVu0CopyVector
                return;
        L18225c:
            r[4] = {};
            goto L182280;
            for (;;)
            {
            L182268:
                r[5].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(DC_ELEMENT(WaterSurfaceInfo, groundWater, call.ram, (r[5].uw[0] + r[17].uw[0]) + 0x70));
                r[2].ud[0] = sx(r[5].uw[0] + r[18].uw[0]);
                DC_ELEMENT(CGroundWater, groundWater, call.ram, r[2].uw[0] + 0x24) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L182280:
                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x182268))
                    return;
            }
            r[20] = {};
            goto L1822b8;
            for (;;)
            {
            L182298:
                r[2].ud[0] = sx(r[20].uw[0] << 4);
                r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x50);
                r[5].ud[0] = sx(r[2].uw[0] + 0x80);
                if (call.callGuest(8, 0x121830, 0x1822b4)) // sceVu0CopyVector
                    return;
            L1822b4:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1822b8:
                r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x182298))
                    return;
            }
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xc40);
            r[6].ud[0] = sx(call.sp() + 0xc50);
            r[7].ud[0] = sx(call.sp() + 0xc60);
            r[8].ud[0] = sx(call.sp() + 0xc70);
            if (call.callGuest(8, 0x1612e0, 0x1822e0)) // CWater::SetVertex
                return;
        L1822e0:
            r[4].ud[0] = sx(r[19].uw[0] + 0xb0);
            r[5].ud[0] = sx(r[17].uw[0] + 0x40);
            if (call.callGuest(8, 0x127ee0, 0x1822f0)) // CFrame::SetPosition
                return;
        L1822f0:
            r[4] = r[19];
            r[5].ud[0] = sx(DC_MEMBER(WaterSurfaceInfo, sizeX, call.ram, r[17].uw[0] + 0x10));
            r[6].ud[0] = sx(DC_MEMBER(WaterSurfaceInfo, sizeZ, call.ram, r[17].uw[0] + 0x14));
            r[2].ud[0] = 0x1d40000;
            r[7].ud[0] = 0x1d3a050;
            if (call.callGuest(8, 0x161410, 0x18230c)) // CWater::SetSize
                return;
        L18230c:
            r[4] = r[19];
            f[12] = DC_MEMBER(WaterSurfaceInfo, params[0], call.ram, r[17].uw[0] + 0x60);
            f[13] = DC_MEMBER(WaterSurfaceInfo, params[1], call.ram, r[17].uw[0] + 0x64);
            f[14] = DC_MEMBER(WaterSurfaceInfo, params[2], call.ram, r[17].uw[0] + 0x68);
            f[15] = DC_MEMBER(WaterSurfaceInfo, params[3], call.ram, r[17].uw[0] + 0x6c);
            if (call.callGuest(8, 0x1607a0, 0x182328)) // CWater::SetParam
                return;
        L182328:
            r[5].ud[0] = static_cast<uint8_t>(DC_MEMBER(WaterSurfaceInfo, color[0], call.ram, r[17].uw[0] + 0x50));
            r[6].ud[0] = static_cast<uint8_t>(DC_MEMBER(WaterSurfaceInfo, color[1], call.ram, r[17].uw[0] + 0x54));
            r[7].ud[0] = static_cast<uint8_t>(DC_MEMBER(WaterSurfaceInfo, color[2], call.ram, r[17].uw[0] + 0x58));
            r[4] = r[19];
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x1607c0, 0x182344)) // CWater::SetColor
                return;
        L182344:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L182348:
            r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18211c))
                    return;
                goto L18211c;
            }
        }
        call.close(0xc90, saves);
    }
    DC_RESUMES(0x1815e0, 0x181620, 0x181634, 0x181648, 0x181650, 0x18169c, 0x1816e8, 0x181718, 0x18173c, 0x181758,
               0x18179c, 0x181764, 0x1817dc, 0x181800, 0x18181c, 0x181834, 0x181844, 0x181864, 0x181878, 0x1816c8,
               0x1818ac, 0x1818bc, 0x1818e8, 0x181904, 0x18195c, 0x18198c, 0x1819ac, 0x1819ec, 0x181a0c, 0x181a20,
               0x181a2c, 0x181a44, 0x181a5c, 0x181910, 0x181aa0, 0x181ac4, 0x181ae4, 0x181b08, 0x181b28, 0x181b4c,
               0x181bb0, 0x181c04, 0x181c1c, 0x181c3c, 0x181c78, 0x181c9c, 0x181cc0, 0x181bbc, 0x181cf8, 0x181d08,
               0x181d20, 0x181d6c, 0x181d64, 0x181d88, 0x181d90, 0x181dfc, 0x181ea0, 0x181eb0, 0x181eec, 0x181ecc,
               0x181f3c, 0x181f4c, 0x181f84, 0x181f98, 0x181fbc, 0x181fdc, 0x18201c, 0x18203c, 0x182064, 0x182098,
               0x1820d8, 0x1820f8, 0x181e28, 0x182244, 0x18225c, 0x182268, 0x1822b4, 0x182298, 0x1822e0, 0x1822f0,
               0x18230c, 0x182328, 0x182344, 0x18211c);
    DC_WAITS(0x1815e0);

    // void LoadObjectParts(): each part of the town's parts info (CEditPartsInfo at 0x1D19BF0): below 24 a built
    // part (edBuildParts by its number), else by its kind (+ 0x244) 1 (edParts1) or 2 and 3 (edParts23), 0x2A0 bytes
    // each (CMapParts); its PTS entry by name (SearchPTS in edPtsBuffer, LoadPTS) and its info (EdInitToEPInfo).
    DC_FUNCTION(0x182390, "LoadObjectParts__Fv", void, LoadObjectParts, ())
    {
        Frame<0xc00> frame;
        World &w = world();
        int editMapList, i, n, i2, i3, i4, i5, i6, editMapList2, partsInfo;
        int subKind, n2, n3, n4, i7, pTS, i8, n5, kind, at_1828b02 = 0;
        int frames, frames2, frames3, frames4, n6;
        Pointer<MapPartsInfo> mapPartsInfo;
        Pointer<CMapParts> mapParts;
        editMapList = w.editMapList;
        Member(LoadObjectPartsFrame, objAnimes, frame + 0xa0) = editMapList + 0x1a260;
        Member(LoadObjectPartsFrame, partsEffects, frame + 0xb0) = editMapList + 0x20660;
        Member(LoadObjectPartsFrame, objTimers, frame + 0xc0) = editMapList + 0x22260;
        Member(LoadObjectPartsFrame, eventPoints, frame + 0xd0) = editMapList + 0x23260;
        for (i = 0; turn(i < 7); i++)
        {
            n = (i << 2) + (frame + 0) + 736;
            *Pointer<uint32_t>(n) = (i << 6) + (frame + 0) + 288;
            *Pointer<uint8_t>(*Pointer<uint32_t>(n)) = 0;
        }
        i2 = 0;
        i3 = 0;
        for (i4 = 0; turn(i4 < 64); i4++)
            Pointer<LoadObjectPartsFrame>(frame + 0)->loaded[i4].name[0] = 0;
        i5 = 0;
        i6 = 0;
        for (;;)
        {
            if (i6 >= 46)
                return;
            loopTurned();
            Member(LoadObjectPartsFrame, parentParts, frame + 0xe0) = 0;
            Member(LoadObjectPartsFrame, hasPts, frame + 0xf0) = 0;
            editMapList2 = w.editMapList;
            mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i6 * 728 + 56592);
            partsInfo = 0;
            Member(LoadObjectPartsFrame, partsNo, frame + 0x108) = i6;
            if (i6 >= 24)
            {
                mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i3 * 728 + 0x13cb0);
                if (i6 >= 30)
                    mapPartsInfo = Pointer<MapPartsInfo>(editMapList2 + i2 * 728 + 0x14dc0);
                subKind = mapPartsInfo->subKind;
                if (subKind != 1)
                {
                    if (subKind != 3 && subKind != 2)
                        goto L1;
                    n2 = (i2 << 3) - i2;
                    mapParts = Pointer<CMapParts>(w.edParts23 + (((n2 << 2) - n2) << 5));
                    Member(LoadObjectPartsFrame, index, frame + 0x10c) = i2;
                    i2++;
                }
                else
                {
                    n3 = (i3 << 3) - i3;
                    mapParts = Pointer<CMapParts>(w.edParts1 + (((n3 << 2) - n3) << 5));
                    Member(LoadObjectPartsFrame, index, frame + 0x10c) = i3;
                    i3++;
                }
            }
            else
            {
                n4 = (i6 << 3) - i6;
                mapParts = Pointer<CMapParts>(w.edBuildParts + (((n4 << 2) - n4) << 5));
                partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, i6);
                Member(LoadObjectPartsFrame, index, frame + 0x10c) = i6;
            }
            i7 = 0;
            for (;;)
            {
                if (i7 >= i5)
                    goto L2;
                loopTurned();
                Member(LoadObjectPartsFrame, entryOffset, frame + 0x110) = ((i7 << 3) + i7) << 2;
                if (!at_105420(mapPartsInfo.address, Member(LoadObjectPartsFrame, entryOffset, frame + 0x110) + (frame + 0) + 768))
                    break;
                i7++;
            }
            Member(LoadObjectPartsFrame, parentParts, frame + 0xe0) = Pointer<LoadObjectPartsFrame>(Member(LoadObjectPartsFrame, entryOffset, frame + 0x110) + (frame + 0))->loaded[0].parts;
        L2:
            pTS = SearchPTS(w.edPtsBuffer, mapPartsInfo);
            if (pTS)
                Member(LoadObjectPartsFrame, hasPts, frame + 0xf0) = 1;
            CMapParts_Initialize(mapParts);
            if (!partsInfo)
            {
                i8 = 0;
                for (;;)
                {
                    if (i8 >= 24)
                        goto L3;
                    loopTurned();
                    n5 = (i8 << 3) - i8;
                    if (mapPartsInfo->subKind == Pointer<CMapParts>((((n5 << 2) - n5) << 5) + w.edBuildParts)->partsKind)
                        break;
                    i8++;
                }
                Member(LoadObjectPartsFrame, partsNo, frame + 0x108) = i8;
            }
        L3:
            kind = mapPartsInfo->kind;
            mapParts->index = Member(LoadObjectPartsFrame, index, frame + 0x10c);
            mapParts->category = kind;
            mapParts->partsNo = Member(LoadObjectPartsFrame, partsNo, frame + 0x108);
            mapParts->partsKind = mapPartsInfo->subKind;
            mapParts->liftY = mapPartsInfo->float264;
            mapParts->word114 = mapPartsInfo->arg240;
            if (Member(LoadObjectPartsFrame, hasPts, frame + 0xf0))
                at_1828b02 = at_1828b0(mapParts.address, pTS, mapPartsInfo.address, Member(LoadObjectPartsFrame, objAnimes, frame + 0xa0), Member(LoadObjectPartsFrame, partsEffects, frame + 0xb0), Member(LoadObjectPartsFrame, objTimers, frame + 0xc0), Member(LoadObjectPartsFrame, eventPoints, frame + 0xd0), Member(LoadObjectPartsFrame, parentParts, frame + 0xe0));
            else
            {
                if (partsInfo)
                {
                    at_1828b02 = ePartsInfoBuff().base + (ePartsInfoBuff().used << 4);
                    CDataAlloc2_1_Alloc(0x1d331b0, (EdInitToEPInfo(w.editMapList + (((((i6 << 3) + i6) << 3) + i6) << 2) + 0x12150, at_1828b02) >> 4) + 1);
                }
                at_183010(mapParts.address, mapPartsInfo.address, Member(LoadObjectPartsFrame, objAnimes, frame + 0xa0), Member(LoadObjectPartsFrame, partsEffects, frame + 0xb0), Member(LoadObjectPartsFrame, objTimers, frame + 0xc0), Member(LoadObjectPartsFrame, eventPoints, frame + 0xd0));
            }
            if (partsInfo)
                CEditPartsInfo_Initialize2(0x1d19bf0, i6, at_1828b02);
            mapParts->partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, Member(LoadObjectPartsFrame, partsNo, frame + 0x108));
            frames = mapParts->frames[3];
            if (frames)
                mapParts->lastLodFrame = frames;
            else
            {
                frames2 = mapParts->frames[2];
                if (frames2)
                    mapParts->lastLodFrame = frames2;
                else
                {
                    frames3 = mapParts->frames[1];
                    if (frames3)
                        mapParts->lastLodFrame = frames3;
                    else
                    {
                        frames4 = mapParts->frames[0];
                        if (frames4)
                            mapParts->lastLodFrame = frames4;
                    }
                }
            }
            if (!Member(LoadObjectPartsFrame, parentParts, frame + 0xe0))
            {
                n6 = ((i5 << 3) + i5) << 2;
                at_105568(n6 + (frame + 0) + 768);
                Pointer<LoadObjectPartsFrame>(n6 + (frame + 0))->loaded[0].parts = mapParts.address;
                i5++;
            }
        L1:
            i6++;
        }
    }

    // void EditPartsObjectOnOff(): every part of the parts info (CEditPartsInfo::GetNextParts from -1) switched on or
    // off by its info (EdPartsObjectOnOff on edBuildParts), then the ground's request check (CEditGround at
    // editGround).
    DC_FUNCTION(0x17ddb0, "EditPartsObjectOnOff__Fv", void, EditPartsObjectOnOff, ())
    {
        World &w = world();
        int nextParts = CEditPartsInfo_GetNextParts(0x1d19bf0, -1);
        for (;;)
        {
            if (nextParts < 0)
            {
                CEditGround_RequestCheck(w.editGround);
                return;
            }
            loopTurned();
            int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, nextParts);
            int n = (nextParts << 3) - nextParts;
            EdPartsObjectOnOff(w.edBuildParts + (((n << 2) - n) << 5), partsInfo, 0);
            nextParts = CEditPartsInfo_GetNextParts(0x1d19bf0, nextParts);
        }
    }

    // void BufferAllClear(): the data buffers cleared (visual, motion, texture, water, various, active).
    DC_FUNCTION(0x125bc0, "BufferAllClear__Fv", void, BufferAllClear, ())
    {
        World &w = world();
        dataAllocCount().count = 0;
        int i = (dataAllocCount().count << 4) + 0x2ab080;
        for (int i2 = 0; turn(i2 < 1690000); i2++)
        {
            *Pointer<Quad>(i) = Quad{};
            i += 16;
        }
        visualData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 600000);
        visualData().size = 600000;
        visualData().used = 0;
        motionData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 200000);
        motionData().size = 200000;
        motionData().used = 0;
        textureData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 300000);
        textureData().size = 300000;
        textureData().used = 0;
        waterData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 90000);
        waterData().size = 90000;
        waterData().used = 0;
        activeData0().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData0().size = 25000;
        activeData0().used = 0;
        activeData1().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData1().size = 25000;
        activeData1().used = 0;
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(0x2ab080, 100000);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 4096;
        w.workBuffer = 0x1c74990;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        waterData().used = 0;
        activeData0().used = 0;
        activeData1().used = 0;
    }

    // void InitializeDataBuffer(): the data buffers set up in the global buffer.
    DC_FUNCTION(0x125990, "InitializeDataBuffer__Fv", void, InitializeDataBuffer, ())
    {
        dataAllocCount().count = 0;
        at_103568((dataAllocCount().count << 4) + 0x2ab080, 0, 0x19c9900);
        waterData().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 10);
        waterData().size = 10;
        waterData().used = 0;
        activeData0().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData0().size = 25000;
        activeData0().used = 0;
        activeData1().base = CDataAlloc_1_1690000_Alloc64(0x2ab080, 25000);
        activeData1().size = 25000;
        waterData().used = 0;
        activeData0().used = 0;
        activeData1().used = 0;
    }

    // void EdLoadMainChara(char *, char *, CDataAlloc2<1> *): the town's character loaded (its model and motions).
    DC_FUNCTION(0x181480, "EdLoadMainChara__FPcPcP14CDataAlloc2<1>", void, EdLoadMainChara, (int a0, int a1, int a2))
    {
        Frame<0xa0> frame;
        World &w = world();
        int n = a2;
        if (!n)
        {
            n = 0x1d3a060;
            charaBuffer().used = 0;
        }
        LoadFile(a0, w.readBuffer, 0);
        CMainChara_Initialize(0x1d331c0);
        for (int i = 0; turn(i < 128); i++)
            CTexAnimeData_Initialize((((((i << 2) + i) << 1) + i) << 3) + 0x1d37450);
        CCharacter_InitializeTexAnime(0x1d331c0, 0x1d37450, 128);
        CCharacter_LoadPackData23(0x1d331c0, w.readBuffer, a1, n, 8, n, 0);
        CFrameAttr_construct(frame + 0x40);
        Member(FrameAttributes, scissor, frame + 0x48) = 0;
        Member(FrameAttributes, renderByte, frame + 0x4c) = 1;
        CFrame_SetAttr(townMainChara().chara.rootFrame, frame + 0x40, 1, 4);
        CCharacter_SetPosition3(0x1d331c0, 0.0f, 0.0f, 0.0f);
        w.edChara = 0x1d331c0;
    }

    // int EdLoadVillager(unsigned int *, char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded (its model,
    // motions and script).
    DC_FUNCTION(0x1860c0, "EdLoadVillager__FPUiPcP12CNPCharacterP14CDataAlloc2<1>", int, EdLoadVillager2, (int a0, int a1, Pointer<CNPCharacter> a2, int a3))
    {
        Frame<0x120> frame;
        int textureGroup = a2->textureGroup;
        at_105568(frame + 0x60);
        a2->textureGroup = textureGroup;
        at_105568(a2.address + 5192);
        if (GetPackFile2(a0, 0x29b0b8, 0))
            at_105058(frame + 0x80, 0x29b0b8);
        else
            at_105058(frame + 0x80, 0x29b078);
        callAt<void>(Pointer<CCharacterVtbl>(a2->vtable)->loadPackData2, int(a2.address), a0, int(frame + 0x80), a3, textureGroup, a3, 0);
        if (a2->rootFrame)
        {
            CFrameAttr_construct(frame + 0xa0);
            Member(FrameAttributes, scissor, frame + 0xa8) = 0;
            Member(FrameAttributes, renderByte, frame + 0xac) = 1;
            CFrame_SetAttr(a2->rootFrame, frame + 0xa0, 1, 4);
        }
        a2->on = 1;
        a2->fadeStep = 8;
        if (world().mapNo >= 11)
        {
            a2->on = 1;
            a2->homeReady = 1;
            a2->talkVariants = 0;
            a2->fade = Float(128.0f).bits;
            int n = frame + 0x100;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x2699d0);
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x2699e0);
            callAt<void>(Pointer<CCharacterVtbl>(a2->vtable)->setPositionPtr, int(a2.address), n);
            callAt<void>(Pointer<CCharacterVtbl>(a2->vtable)->setRotationPtr, int(a2.address), int(frame + 0x110));
            a2->motionNo = 0;
            a2->motionFlags = 0;
            a2->motionOverride = 0xbf800000;
        }
        a2->textureGroup = textureGroup;
        return 1;
    }

    // void EdLoadVillager(char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded by name.
    DC_FUNCTION(0x186290, "EdLoadVillager__FPcP12CNPCharacterP14CDataAlloc2<1>", void, EdLoadVillager, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (!a0 || !*Pointer<uint8_t>(a0))
            return;
        GetEditDataDir(frame + 0x80);
        at_105058(frame + 0x40, 0x29b0a8);
        if (!LoadFile2(frame + 0x40, w.readBuffer, 0, 0))
            return;
        EdLoadVillager2(w.readBuffer, a0, a1, a2);
    }

    // void EdInitVilagerPosition(CNPCharacter *, VILLAGER_INFO *, CEditGround *, float (*)[4]): a villager placed on
    // the ground (its position, its angle, its route).
    DC_FUNCTION(0x186510, "EdInitVilagerPosition__FP12CNPCharacterP13VILLAGER_INFOP11CEditGroundPA4_f", void, EdInitVilagerPosition, (int a0, Pointer<VillagerInfo> a1, int a2, int a3))
    {
        Frame<0x210> frame;
        int i, n, number, n2, n3, i2, n4, i3, i4, i5;
        int n5, randomVillager, i6, randomMoveVillager, n6, n7, i7, i8, n8, i9;
        int n9, partsObject, randomVillager2, i10, n10, partsNo, n11, n12, n13, n14;
        Pointer<VillagerInfo> villagerInfo, villagerInfo2, villagerInfo3, villagerInfo4, villagerInfo5, villagerInfo6;
        Pointer<CNPCharacter> nPCharacter, nPCharacter2;
        Float w;
        Pointer<EditPartRecord> partsInfo;
        if (world().mapNo >= 11)
        {
            RestoreVillagerInfo(a1);
            i = 0;
            for (;;)
            {
                if (i >= 10)
                    return;
                loopTurned();
                n = 1;
                villagerInfo = Pointer<VillagerInfo>((((i << 3) + i) << 4) + a1.address);
                number = villagerInfo->number;
                if (number >= 0)
                {
                    if (CEditGround_GetPeoplePos(a2, number, frame + 0x100))
                    {
                        Member(FVector, z, frame + 0xf8) = 0;
                        Pointer<FVector>(frame + 0xf0)->x = 0;
                        n2 = frame + 0x10c;
                        Member(FVector, y, frame + 0xf4) = Member(EdInitVilagerPositionFrame, peoplePos.w, uint32_t(n2));
                        Member(EdInitVilagerPositionFrame, peoplePos.w, uint32_t(n2)) = Float(1.0f).bits;
                        villagerInfo->placed = 1;
                        sceVu0CopyVector(frame + 0xe0, frame + 0x100);
                        sceVu0CopyVector(villagerInfo.address + 112, frame + 0xe0);
                        sceVu0CopyVector(villagerInfo.address + 128, frame + 0xf0);
                    }
                    else
                        n = 0;
                    n3 = (i << 5) + i;
                    nPCharacter = Pointer<CNPCharacter>(a0 + ((n3 + (n3 << 2)) << 5));
                    CNPCharacter_ClearSeq(nPCharacter);
                    nPCharacter->talkVariants = 0;
                    nPCharacter->talkInfo = villagerInfo->number;
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setPositionPtr, int(nPCharacter.address), int(frame + 0xe0));
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->setRotationXyz, int(nPCharacter.address), Float(asFloat(Pointer<FVector>(frame + 0xf0)->x)), Float(asFloat(Member(FVector, y, frame + 0xf4))), Float(asFloat(Member(FVector, z, frame + 0xf8))));
                    nPCharacter->homeReady = n;
                }
                i++;
            }
        }
        for (i2 = 0; turn(a1[i2].name[0]); i2++)
        {
        }
        RestoreVillagerInfo(a1);
        n4 = i2 >> 1;
        Member(EdInitVilagerPositionFrame, toPlace, frame + 0xa0) = i2 - n4;
        Member(EdInitVilagerPositionFrame, seed, frame + 0xbc) = at_1046f8();
        for (i3 = 0; turn(i3 < 10); i3++)
            a1[i3].placed = 0;
        while (turn(a1[i2].name[0]))
            i2++;
        i4 = 0;
        for (i5 = 0; turn(i5 < 10); i5++)
        {
            villagerInfo2 = Pointer<VillagerInfo>((((i5 << 3) + i5) << 4) + a1.address);
            n5 = villagerInfo2.address + 64;
            if (!villagerInfo2->placed && !villagerInfo2->walks)
            {
                i4++;
                Member(VillagerInfo, placed, uint32_t(n5)) = 1;
                if (i4 >= n4)
                    break;
            }
        }
        while (turn(i4 < n4))
        {
            randomVillager = GetRandomVillager(a1);
            villagerInfo3 = Pointer<VillagerInfo>((((randomVillager << 3) + randomVillager) << 4) + a1.address);
            villagerInfo3->placed = 1;
            villagerInfo3->walks = 0;
            i4++;
        }
        for (i6 = 0; turn(i6 < int(Member(EdInitVilagerPositionFrame, toPlace, frame + 0xa0))); i6++)
        {
            randomMoveVillager = GetRandomMoveVillager(a1);
            if (randomMoveVillager < 0)
                break;
            n6 = ((randomMoveVillager << 3) + randomMoveVillager) << 4;
            villagerInfo4 = Pointer<VillagerInfo>(n6 + a1.address);
            Member(EdInitVilagerPositionFrame, placedFlag, frame + 0xd0) = villagerInfo4.address + 64;
            villagerInfo4->placed = 1;
            Member(EdInitVilagerPositionFrame, walksFlag, frame + 0xc0) = villagerInfo4.address + 84;
            villagerInfo4->walks = 1;
            n7 = 0;
            i7 = 0;
            if (a3)
            {
                i7 = 1;
                sceVu0CopyVector(frame + 0 + 272, a3);
            }
            for (i8 = 0; turn(i8 < 10); i8++)
            {
                if (Member(VillagerInfo, walks, Member(EdInitVilagerPositionFrame, walksFlag, frame + 0xc0)))
                {
                    n8 = i7;
                    i7++;
                    sceVu0CopyVector((n8 << 4) + (frame + 0) + 272, a1.address + (((i8 << 3) + i8) << 4) + 112);
                }
            }
            for (i9 = 0; turn(i9 < i7); i9++)
                *Pointer<uint32_t>((i9 << 4) + (frame + 0) + 284) = 0x43480000;
            n9 = frame + 0x1dc;
            Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = Float(-1.0f).bits;
            partsObject = CEditGround_GetPartsObject(a2, Pointer<VillagerInfo>(n6 + a1.address)->partsNo);
            if (partsObject)
            {
                sceVu0CopyVector(frame + 0x1d0, partsObject + 16);
                Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = Float(200.0f).bits;
            }
            while (turn(true))
            {
                if (CEditGround_GetRandomPlanePos(a2, frame + 0x1c0, frame + 0x110, i7, frame + 0x1d0))
                    goto L1;
                w = asFloat(Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)));
                if (w > 500.0f)
                    break;
                Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = (w + 100.0f).bits;
            }
            Member(EdInitVilagerPositionFrame, partPos.w, uint32_t(n9)) = Float(-1.0f).bits;
            if (CEditGround_GetRandomPlanePos(a2, frame + 0x1c0, frame + 0x110, i7, frame + 0x1d0))
            {
                sceVu0CopyVector(a1.address + n6 + 112, frame + 0x1c0);
                goto L2;
            }
            n7 = 1;
            goto L2;
        L1:
            sceVu0CopyVector(a1.address + n6 + 112, frame + 0x1c0);
        L2:
            if (n7)
                Member(VillagerInfo, placed, Member(EdInitVilagerPositionFrame, placedFlag, frame + 0xd0)) = 0;
        }
        randomVillager2 = GetRandomVillager(a1);
        while (turn(randomVillager2 >= 0))
        {
            villagerInfo5 = Pointer<VillagerInfo>((((randomVillager2 << 3) + randomVillager2) << 4) + a1.address);
            villagerInfo5->placed = 1;
            villagerInfo5->walks = 0;
            randomVillager2 = GetRandomVillager(a1);
        }
        i10 = 0;
        for (;;)
        {
            if (i10 >= 10)
            {
                at_1046e8(Member(EdInitVilagerPositionFrame, seed, frame + 0xbc));
                return;
            }
            loopTurned();
            villagerInfo6 = Pointer<VillagerInfo>(a1.address + (((i10 << 3) + i10) << 4));
            if (villagerInfo6->placed)
            {
                sceVu0CopyVector(frame + 0x1e0, villagerInfo6.address + 112);
                sceVu0CopyVector(frame + 0x1f0, villagerInfo6.address + 128);
                n10 = 0;
                partsNo = villagerInfo6->partsNo;
                if (partsNo < 0)
                {
                    n11 = (i10 << 5) + i10;
                    Pointer<CNPCharacter>(((n11 + (n11 << 2)) << 5) + a0)->partsNo = partsNo;
                    n10 = 1;
                }
                else
                {
                    n12 = (i10 << 5) + i10;
                    Pointer<CNPCharacter>(((n12 + (n12 << 2)) << 5) + a0)->partsNo = partsNo;
                    if (CEditGround_GetPartsObject(a2, villagerInfo6->partsNo))
                    {
                        partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, villagerInfo6->partsNo));
                        if (int(partsInfo->inUse) > 0 && *Pointer<uint32_t>((villagerInfo6->partsEntry << 5) + partsInfo.address + 44))
                            n10 = 1;
                        if (CEditPartsInfo_CheckComplete(0x1d19bf0, villagerInfo6->partsNo) && !CEditPartsInfo_GetCompEvent(0x1d19bf0, villagerInfo6->partsNo) && villagerInfo6->waitCompEvent)
                            n10 = 0;
                    }
                }
                if (!villagerInfo6->walks)
                {
                    if (CEditGround_GetPeoplePos(a2, villagerInfo6->number, frame + 0x200))
                    {
                        Member(FVector, z, frame + 0x1f8) = 0;
                        Pointer<FVector>(frame + 0x1f0)->x = 0;
                        n13 = frame + 0x20c;
                        Member(FVector, y, frame + 0x1f4) = Member(FVector, w, uint32_t(n13));
                        Member(FVector, w, uint32_t(n13)) = Float(1.0f).bits;
                        sceVu0CopyVector(frame + 0x1e0, frame + 0x200);
                        sceVu0CopyVector(villagerInfo6.address + 112, frame + 0x1e0);
                        sceVu0CopyVector(villagerInfo6.address + 128, frame + 0x1f0);
                    }
                    else
                        n10 = 0;
                }
                n14 = (i10 << 5) + i10;
                nPCharacter2 = Pointer<CNPCharacter>(a0 + ((n14 + (n14 << 2)) << 5));
                CNPCharacter_ClearSeq(nPCharacter2);
                nPCharacter2->talkVariants = villagerInfo6->walks;
                nPCharacter2->talkInfo = villagerInfo6->number;
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->setPositionPtr, int(nPCharacter2.address), int(frame + 0x1e0));
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->setRotationXyz, int(nPCharacter2.address), Float(asFloat(Pointer<FVector>(frame + 0x1f0)->x)), Float(asFloat(Member(FVector, y, frame + 0x1f4))), Float(asFloat(Member(FVector, z, frame + 0x1f8))));
                nPCharacter2->homeReady = n10;
                nPCharacter2->motionNo = 0;
                nPCharacter2->motionFlags = 0;
                nPCharacter2->motionOverride = 0xbf800000;
            }
            i10++;
        }
    }

    // void SetPacketReadBuffer(int, int): the read buffer and the packet buffers set up.
    DC_FUNCTION(0x125ae0, "SetPacketReadBuffer__Fii", void, SetPacketReadBuffer, (int a0, int a1))
    {
        World &w = world();
        w.readBuffer = CDataAlloc_1_1690000_Alloc64(0x2ab080, a1);
        packetWorkBuffer().base = 0;
        packetWorkBuffer().size = 2048;
        w.workBuffer = 0x1c74990;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        at_104698(0x298d88);
    }

    // void EdInitVilager(VILLAGER_INFO *, CEditGround *, ...): the town's villagers loaded and placed.
    DC_FUNCTION(0x185f40, "EdInitVilager__FP13VILLAGER_INFOP11CEditGroundP1", void, EdInitVilager, (int a0, int a1, int a2))
    {
        Frame<0x140> frame;
        int readBuffer = world().readBuffer;
        if (a2)
            readBuffer = a2;
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            Pointer<VillagerInfo> villagerInfo(a0 + (((i << 3) + i) << 4));
            int n = (i << 2) + (frame + 0) + 128;
            *Pointer<uint32_t>(n) = villagerInfo.address;
            villagerInfo->placed = 0;
            int n2 = (i << 5) + i;
            int n3 = (n2 + (n2 << 2)) << 5;
            int n4 = n3 + 0x1d25b90;
            CNPCharacter_Initialize(n4);
            Member(CNPCharacter, textureGroup, uint32_t(n3 + 0x1d2701c)) = i + 54;
            int n5 = *Pointer<uint32_t>(n);
            at_105568(n4 + 5192);
            GetEditDataDir(frame + 0xf0);
            at_105058(frame + 0xb0, 0x29b0a8);
            if (a2)
            {
                LoadFileBG(frame + 0xb0, readBuffer, frame + 0x13c);
                readBuffer += ((((int(Pointer<FileSize>(frame + 0x13c)->size) >> 6) + 1) << 6) >> 4) << 4;
            }
            else
                EdLoadVillager(n5, n4, 0x1d1b360);
            i++;
        }
    }

    // EdVillagerAppearMove(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x185720, "EdVillagerAppearMove__Fiii", void, EdVillagerAppearMove, (int a0, int a1, int a2))
    {
        if (a0 < 0)
            return;
        if (a0 >= 16)
            return;
        int n = ((a0 << 1) + a0) << 2;
        if (a2 < int(Member(VillagerAppear, priority, uint32_t(n + 0x1d3cb64))))
            return;
        Member(VillagerAppear, moveTo, uint32_t(n + 0x1d3cb68)) = a1;
    }

    // RestoreVillagerInfo(VILLAGER_INFO *): a leaf (no calls).
    DC_FUNCTION(0x185780, "RestoreVillagerInfo__FP13VILLAGER_INFO", void, RestoreVillagerInfo, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            int n = ((i << 3) + i) << 4;
            int i2 = n + 0x1d3cc20;
            int i3 = a0 + n;
            int i4 = 9;
            do
            {
                Quad quad = *Pointer<Quad>(i2);
                i2 += 16;
                i4--;
                *Pointer<Quad>(i3) = quad;
                i3 += 16;
            } while (turn(i4 > 0));
            i++;
        }
    }

    // EdSelectVillager(VILLAGER_INFO *, float, EDIT_MAP_INFO *): it calls EdInitVillagerTable, EdGetTime.
    DC_FUNCTION(0x1857e0, "EdSelectVillager__FP13VILLAGER_INFOfP13EDIT_MAP_INFO", int, EdSelectVillager, (Pointer<VillagerInfo> a0, Float a1, int a2))
    {
        int i, i2, i3, state, i4, table, state2, n, i5, i6;
        int n2, chosen, n3, i7, i8, i9, i10, chosen2, moveTo, i11;
        int i12;
        Quad quad, quad2;
        Pointer<VillagerAppear> villagerAppear;
        EdInitVillagerTable(a1, a2);
        EdGetTime(a1);
        for (i = 0; turn(i < 10); i++)
            Element(VillagerControl, chosen, uint32_t((i << 2) + 0x1d3cb30)) = -1;
        i2 = 0;
        for (i3 = 0; turn(i3 < 16 && i2 < 6); i3++)
        {
            state = Pointer<VillagerAppear>((((i3 << 1) + i3) << 2) + 0x1d3cb60)->state;
            if (state == 4 || state == 2)
            {
                Element(VillagerControl, chosen, uint32_t((i2 << 2) + 0x1d3cb30)) = i3;
                i2++;
            }
        }
        for (i4 = 0; turn(i4 < 10 && i2 < 6); i4++)
        {
            table = Element(VillagerControl, table, uint32_t((i4 << 2) + 0x1d3cb00));
            if (table < 0)
                break;
            state2 = Pointer<VillagerAppear>((((table << 1) + table) << 2) + 0x1d3cb60)->state;
            if (state2 != 3 && state2 != 1)
            {
                n = 0;
                i5 = 0;
                for (;;)
                {
                    if (i5 >= i2)
                        goto L1;
                    loopTurned();
                    if (Element(VillagerControl, chosen, uint32_t((i5 << 2) + 0x1d3cb30)) == table)
                        break;
                    i5++;
                }
                n = 1;
            L1:
                if (!n)
                {
                    Element(VillagerControl, chosen, uint32_t((i2 << 2) + 0x1d3cb30)) = table;
                    i2++;
                }
            }
        }
        for (i6 = 0; turn(i6 < 10); i6++)
        {
            n2 = (i6 << 2) + 0x1d3cb30;
            chosen = Element(VillagerControl, chosen, uint32_t(n2));
            if (chosen < 0)
                a0[i6].name[0] = 0;
            else
            {
                n3 = ((i6 << 3) + i6) << 4;
                i7 = a0.address + n3;
                i8 = (((chosen << 3) + chosen) << 4) + a2 + 0x18400;
                i9 = 9;
                i10 = i7;
                do
                {
                    quad = *Pointer<Quad>(i8);
                    i8 += 16;
                    i9--;
                    *Pointer<Quad>(i10) = quad;
                    i10 += 16;
                } while (turn(i9 > 0));
                chosen2 = Element(VillagerControl, chosen, uint32_t(n2));
                villagerAppear = Pointer<VillagerAppear>((((chosen2 << 1) + chosen2) << 2) + 0x1d3cb60);
                if (villagerAppear->state)
                {
                    moveTo = villagerAppear->moveTo;
                    if (moveTo >= 0)
                        Pointer<VillagerInfo>(n3 + a0.address)->walks = moveTo;
                }
                i11 = n3 + 0x1d3cc20;
                i12 = 9;
                do
                {
                    quad2 = *Pointer<Quad>(i7);
                    i7 += 16;
                    i12--;
                    *Pointer<Quad>(i11) = quad2;
                    i11 += 16;
                } while (turn(i12 > 0));
            }
        }
        if (i6 >= 9)
            return i6;
        a0[i6].name[0] = 0;
        return i6;
    }

    // EdCheckVillagerIn(int, VILLAGER_INFO *): it calls CEditPartsInfo::GetPartsInfo.
    DC_FUNCTION(0x185af0, "EdCheckVillagerIn__FiP13VILLAGER_INFO", int, EdCheckVillagerIn, (int a0, Pointer<VillagerInfo> a1))
    {
        if (a0 < 0 || a0 >= 16)
            return 0;
        int state = Pointer<VillagerAppear>((((a0 << 1) + a0) << 2) + 0x1d3cb60)->state;
        if (state != 1)
        {
            if (state)
                return 0;
            for (int i = 0; turn(i < 10); i++)
            {
                if (a0 == Element(VillagerControl, chosen, uint32_t((i << 2) + 0x1d3cb30)))
                    return 0;
            }
        }
        int partsNo = a1->partsNo;
        if (partsNo < 0)
            return 1;
        int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo);
        if (!partsInfo)
            return 0;
        int partsEntry = a1->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t((partsEntry << 5) + partsInfo + 44)))
            return 0;
        return 1;
    }

    // EdCheckVillager(int, VILLAGER_INFO *, CEditGround *): it calls CEditPartsInfo::GetPartsInfo,
    // CEditGround::GetPartsObject.
    DC_FUNCTION(0x185c50, "EdCheckVillager__FiP13VILLAGER_INFOP11CEditGround", int, EdCheckVillager, (int a0, Pointer<VillagerInfo> a1, int a2))
    {
        if (a0 < 0 || a0 >= 16)
            return 0;
        if (!a2)
            return 0;
        int partsNo = a1->partsNo;
        if (partsNo < 0)
            return 1;
        int partsInfo = CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo);
        if (!partsInfo)
            return 0;
        if (!CEditGround_GetPartsObject(a2, a1->partsNo))
            return 0;
        int partsEntry = a1->partsEntry;
        if (partsEntry < 0)
            return 0;
        if (!Member(EditPartPiece, got, uint32_t((partsEntry << 5) + partsInfo + 44)))
            return 0;
        return 1;
    }

    // GetRandomVillager(VILLAGER_INFO *): it calls rand.
    DC_ROUTINE(0x185d50, "GetRandomVillager__FP13VILLAGER_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185d6c: goto L185d6c;
        case 0x185da0: goto L185da0;
        case 0x185e04: goto L185e04;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = 0x269970;
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 2;
        for (;;)
        {
        L185d6c:
            lq(call.ram, r[6].uw[0], &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x185d6c))
                return;
        }
        r[2].ud[0] = dword(call, r[6].uw[0]);
        dword(call, r[5].uw[0]) = r[2].ud[0];
        r[16] = {};
        r[5] = {};
        goto L185ddc;
        for (;;)
        {
        L185da0:
            r[3].ud[0] = sx((((r[5].uw[0] << 3) + r[5].uw[0]) << 4) + r[4].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(VillagerInfo, placed, call.ram, r[3].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(VillagerInfo, name[0], call.ram, r[3].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                    DC_ELEMENT(GetRandomVillagerFrame, candidates, call.ram, r[2].uw[0] + 0x20) = r[5].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                }
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L185ddc:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x185da0))
                return;
        }
        if (sd(r[16].ud[0]) <= 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (call.callGuest(8, 0x1046f8, 0x185e04)) // rand
                return;
        L185e04:
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[16].uw[0]);
            if (r[16].ud[0] == 0)
            {
                call.ctx->pc = 0x185e10; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(DC_ELEMENT(GetRandomVillagerFrame, candidates, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0x20));
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x185d50, 0x185d6c, 0x185da0, 0x185e04);

    // GetRandomMoveVillager(VILLAGER_INFO *): it calls rand.
    DC_ROUTINE(0x185e40, "GetRandomMoveVillager__FP13VILLAGER_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185e5c: goto L185e5c;
        case 0x185e90: goto L185e90;
        case 0x185f00: goto L185f00;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = 0x2699a0;
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 2;
        for (;;)
        {
        L185e5c:
            lq(call.ram, r[6].uw[0], &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x185e5c))
                return;
        }
        r[2].ud[0] = dword(call, r[6].uw[0]);
        dword(call, r[5].uw[0]) = r[2].ud[0];
        r[16] = {};
        r[5] = {};
        goto L185ed8;
        for (;;)
        {
        L185e90:
            r[3].ud[0] = sx((((r[5].uw[0] << 3) + r[5].uw[0]) << 4) + r[4].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(VillagerInfo, placed, call.ram, r[3].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(VillagerInfo, name[0], call.ram, r[3].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(VillagerInfo, walks, call.ram, r[3].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                        DC_ELEMENT(GetRandomMoveVillagerFrame, candidates, call.ram, r[2].uw[0] + 0x20) = r[5].uw[0];
                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    }
                }
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L185ed8:
            r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x185e90))
                return;
        }
        if (sd(r[16].ud[0]) <= 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (call.callGuest(8, 0x1046f8, 0x185f00)) // rand
                return;
        L185f00:
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[16].uw[0]);
            if (r[16].ud[0] == 0)
            {
                call.ctx->pc = 0x185f0c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(DC_ELEMENT(GetRandomMoveVillagerFrame, candidates, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0x20));
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x185e40, 0x185e5c, 0x185e90, 0x185f00);

    // EdInitVillagerOnOff(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CEditGround::GetPartsObject,
    // CEditPartsInfo::GetPartsInfo, CEditPartsInfo::CheckComplete, CEditPartsInfo::GetCompEvent.
    DC_FUNCTION(0x186360, "EdInitVillagerOnOff__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", void, EdInitVillagerOnOff, (int a0, int a1, int a2))
    {
        int i, n, partsNo, n2, n3, n4;
        Pointer<VillagerInfo> villagerInfo;
        Pointer<CNPCharacter> nPCharacter;
        Pointer<EditPartRecord> partsInfo;
        i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            villagerInfo = Pointer<VillagerInfo>(a1 + (((i << 3) + i) << 4));
            if (villagerInfo->placed)
            {
                n = 0;
                partsNo = villagerInfo->partsNo;
                if (partsNo >= 0)
                {
                    n2 = (i << 5) + i;
                    nPCharacter = Pointer<CNPCharacter>(((n2 + (n2 << 2)) << 5) + a0);
                    if (int(nPCharacter->talkInfo) >= 0)
                    {
                        nPCharacter->partsNo = partsNo;
                        if (!CEditGround_GetPartsObject(a2, villagerInfo->partsNo))
                            goto L1;
                        partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, villagerInfo->partsNo));
                        if (int(partsInfo->inUse) > 0 && *Pointer<uint32_t>((villagerInfo->partsEntry << 5) + partsInfo.address + 44))
                            n = 1;
                        if (!CEditPartsInfo_CheckComplete(0x1d19bf0, villagerInfo->partsNo) || CEditPartsInfo_GetCompEvent(0x1d19bf0, villagerInfo->partsNo) || !villagerInfo->waitCompEvent)
                            goto L1;
                        n = 0;
                        goto L1;
                    }
                }
                n3 = (i << 5) + i;
                Pointer<CNPCharacter>(((n3 + (n3 << 2)) << 5) + a0)->partsNo = partsNo;
                n = 1;
            L1:
                n4 = (i << 5) + i;
                Pointer<CNPCharacter>(((n4 + (n4 << 2)) << 5) + a0)->homeReady = n;
            }
            i++;
        }
    }

    // CCollisionMDT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x125970, "Initialize__13CCollisionMDTFv", void, CCollisionMDT_Initialize, (Pointer<CCollisionMDT> self))
    {
        self->mdtData = 0;
        self->polyList = 0;
        self->polyCount = 0;
    }

    // htoi(char *): a leaf (no calls).
    DC_FUNCTION(0x125e20, "htoi__FPc", int, htoi, (int a0))
    {
        int i = a0;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            int n = i;
            i++;
            if (!*Pointer<uint8_t>(n))
                break;
            loopTurned();
            i2++;
        }
        int n2 = 1;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= i2)
                return i3;
            loopTurned();
            int n3 = *Pointer<uint8_t>(i2 - i4 + a0 - 1);
            int n4 = 0;
            if (n3 >= 48 && n3 < 58)
                n4 = n3 - 48;
            if (n3 >= 97 && n3 < 103)
                n4 = n3 - 87;
            if (n3 >= 65 && n3 < 71)
                n4 = n3 - 55;
            i3 += n4 * n2;
            n2 = n2 << 4;
            i4++;
        }
    }

    // SetFrameAttr(CFrame *, int): it calls htoi, SetFrameAttr.
    DC_ROUTINE(0x125ef0, "SetFrameAttr__FP6CFramei", calls, v0)
    {
        bool recursed = false; // the generated code's (Call::recursedReturn)
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x125f30: goto L125f30;
        case 0x12617c: goto L12617c;
        case 0x125f6c: goto L125f6c;
        case 0x126284: goto L126284;
        case 0x126274: goto L126274;
        default: break;
        }
        r[29].ud[0] = sx(call.sp() + 0xffffffc0);
        sq(call.ram, (call.sp() + 0x20), &r[31]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[12] = r[4];
        r[16] = r[5];
        r[10].ud[0] = 1;
        DC_FIELD(CFrame, attr.scissor, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[10].uw[0]);
        DC_FIELD(CFrame, attr.attrFloat, call.ram, r[4].uw[0]) = 0x43160000;
        r[11].ud[0] = sx(r[12].uw[0] + 0x118);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CFrame, name, call.ram, r[4].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[10] = {};
        }
        r[11].ud[0] = sx(r[11].uw[0] + 0x1);
    L125f30:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[10] = {};
            goto L126258;
        }
        r[4].ud[0] = 0x5f;
        if (r[3].ud[0] == r[4].ud[0])
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0] - 0x1)));
            if (r[3].ud[0] == r[4].ud[0])
                goto L126258;
        }
        r[11].ud[0] = sx(r[11].uw[0] + 0x1);
        if (call.checkpoint(32, 0x125f30))
            return;
        goto L125f30;
    L125f6c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = 0x56;
            if (r[3].ud[0] != r[4].ud[0])
            {
                r[4].ud[0] = 0x76;
                if (r[3].ud[0] != r[4].ud[0])
                {
                    r[4].ud[0] = 0x4f;
                    if (r[3].ud[0] != r[4].ud[0])
                    {
                        r[4].ud[0] = 0x6f;
                        if (r[3].ud[0] != r[4].ud[0])
                        {
                            r[4].ud[0] = 0x54;
                            if (r[3].ud[0] != r[4].ud[0])
                            {
                                r[4].ud[0] = 0x74;
                                if (r[3].ud[0] != r[4].ud[0])
                                {
                                    r[4].ud[0] = 0x42;
                                    if (r[3].ud[0] != r[4].ud[0])
                                    {
                                        r[4].ud[0] = 0x62;
                                        if (r[3].ud[0] != r[4].ud[0])
                                        {
                                            r[4].ud[0] = 0x4d;
                                            if (r[3].ud[0] != r[4].ud[0])
                                            {
                                                r[4].ud[0] = 0x6d;
                                                if (r[3].ud[0] != r[4].ud[0])
                                                {
                                                    r[4].ud[0] = 0x53;
                                                    if (r[3].ud[0] != r[4].ud[0])
                                                    {
                                                        r[4].ud[0] = 0x73;
                                                        if (r[3].ud[0] != r[4].ud[0])
                                                        {
                                                            r[4].ud[0] = 0x46;
                                                            if (r[3].ud[0] != r[4].ud[0])
                                                            {
                                                                r[4].ud[0] = 0x66;
                                                                if (r[3].ud[0] != r[4].ud[0])
                                                                {
                                                                    r[4].ud[0] = 0x5a;
                                                                    if (r[3].ud[0] != r[4].ud[0])
                                                                    {
                                                                        r[4].ud[0] = 0x7a;
                                                                        if (r[3].ud[0] != r[4].ud[0])
                                                                        {
                                                                            r[4].ud[0] = 0x41;
                                                                            if (r[3].ud[0] != r[4].ud[0])
                                                                            {
                                                                                r[4].ud[0] = 0x61;
                                                                                if (r[3].ud[0] != r[4].ud[0])
                                                                                {
                                                                                    r[4].ud[0] = 0x4e;
                                                                                    if (r[3].ud[0] != r[4].ud[0])
                                                                                    {
                                                                                        r[4].ud[0] = 0x6e;
                                                                                        if (r[3].ud[0] != r[4].ud[0])
                                                                                        {
                                                                                            r[4].ud[0] = 0x43;
                                                                                            if (r[3].ud[0] != r[4].ud[0])
                                                                                            {
                                                                                                r[4].ud[0] = 0x63;
                                                                                                if (r[3].ud[0] != r[4].ud[0])
                                                                                                {
                                                                                                    goto L126254;
                                                                                                }
                                                                                            }
                                                                                            r[3].ud[0] = 1;
                                                                                            DC_FIELD(CFrame, attr.ownLight, call.ram, r[12].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                                                                                            r[3].ud[0] = 0x43000000;
                                                                                            DC_FIELD(CFrame, attr.ambientR, call.ram, r[12].uw[0]) = r[3].uw[0];
                                                                                            DC_FIELD(CFrame, attr.ambientG, call.ram, r[12].uw[0]) = r[3].uw[0];
                                                                                            DC_FIELD(CFrame, attr.ambientB, call.ram, r[12].uw[0]) = r[3].uw[0];
                                                                                            DC_FIELD(CFrame, attr.ambientA, call.ram, r[12].uw[0]) = r[3].uw[0];
                                                                                            goto L126254;
                                                                                        }
                                                                                    }
                                                                                    DC_FIELD(CFrame, attr.scissor, call.ram, r[12].uw[0]) = static_cast<uint8_t>(0);
                                                                                    goto L126254;
                                                                                }
                                                                            }
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0] + 0x1)));
                                                                            DC_MEMBER(SetFrameAttrFrame, code[0], call.ram, call.sp() + 0x3c) = static_cast<uint8_t>(r[3].uw[0]);
                                                                            r[11].ud[0] = sx(r[11].uw[0] + 0x2);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0])));
                                                                            r[5].ud[0] = sx(call.sp() + 0x3d);
                                                                            DC_MEMBER(SetFrameAttrFrame, code[1], call.ram, r[5].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                                                                            DC_MEMBER(SetFrameAttrFrame, code[2], call.ram, call.sp() + 0x3e) = static_cast<uint8_t>(0);
                                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SetFrameAttrFrame, code[0], call.ram, call.sp() + 0x3c)));
                                                                            r[3].ud[0] = sd(r[4].ud[0]) < 97 ? 1 : 0;
                                                                            if (r[3].ud[0] == 0)
                                                                            {
                                                                                r[1].ud[0] = sd(r[4].ud[0]) < 123 ? 1 : 0;
                                                                                if (r[1].ud[0] != 0)
                                                                                {
                                                                                    r[3].ud[0] = sx(r[4].uw[0] - 0x20);
                                                                                    DC_MEMBER(SetFrameAttrFrame, code[0], call.ram, call.sp() + 0x3c) = static_cast<uint8_t>(r[3].uw[0]);
                                                                                }
                                                                            }
                                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SetFrameAttrFrame, code[1], call.ram, r[5].uw[0])));
                                                                            r[3].ud[0] = sd(r[4].ud[0]) < 97 ? 1 : 0;
                                                                            if (r[3].ud[0] == 0)
                                                                            {
                                                                                r[1].ud[0] = sd(r[4].ud[0]) < 123 ? 1 : 0;
                                                                                if (r[1].ud[0] != 0)
                                                                                {
                                                                                    r[3].ud[0] = sx(r[4].uw[0] - 0x20);
                                                                                    DC_MEMBER(SetFrameAttrFrame, code[1], call.ram, r[5].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                                                                                }
                                                                            }
                                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SetFrameAttrFrame, code[0], call.ram, call.sp() + 0x3c)));
                                                                            r[4].ud[0] = 0x50;
                                                                            if (r[6].ud[0] == r[4].ud[0])
                                                                            {
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SetFrameAttrFrame, code[1], call.ram, r[5].uw[0])));
                                                                                if (r[3].ud[0] == r[4].ud[0])
                                                                                {
                                                                                    r[3].ud[0] = 1;
                                                                                    DC_FIELD(CFrame, attr.blend, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                    goto L126254;
                                                                                }
                                                                            }
                                                                            r[4].ud[0] = 0x4e;
                                                                            if (r[6].ud[0] == r[4].ud[0])
                                                                            {
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SetFrameAttrFrame, code[1], call.ram, r[5].uw[0])));
                                                                                if (r[3].ud[0] == r[4].ud[0])
                                                                                {
                                                                                    r[3].ud[0] = sx(0xffffffff);
                                                                                    DC_FIELD(CFrame, attr.blend, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                    goto L126254;
                                                                                }
                                                                            }
                                                                            r[4].ud[0] = sx(call.sp() + 0x3c);
                                                                            if (call.callGuest(8, 0x125e20, 0x12617c)) // htoi
                                                                                return;
                                                                        L12617c:
                                                                            DC_FIELD(CFrame, attr.alphaRef, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                            goto L126254;
                                                                        }
                                                                    }
                                                                    DC_FIELD(CFrame, attr.zWrite, call.ram, r[12].uw[0]) = static_cast<uint8_t>(0);
                                                                    goto L126254;
                                                                }
                                                            }
                                                            DC_FIELD(CFrame, attr.renderByte, call.ram, r[12].uw[0]) = static_cast<uint8_t>(0);
                                                            goto L126254;
                                                        }
                                                    }
                                                    r[3].ud[0] = 1;
                                                    DC_FIELD(CFrame, attr.renderBit, call.ram, r[12].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                                                    goto L126254;
                                                }
                                            }
                                            r[3].ud[0] = 1;
                                            DC_FIELD(CFrame, attr.renderAttr, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                            goto L126254;
                                        }
                                    }
                                    r[11].ud[0] = sx(r[11].uw[0] + 0x1);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0])));
                                    if (r[4].ud[0] == 0)
                                    {
                                        r[11].ud[0] = sx(r[11].uw[0] - 0x1);
                                        goto L126254;
                                    }
                                    r[3].ud[0] = 0x59;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 0x79;
                                        if (r[4].ud[0] != r[3].ud[0])
                                            goto L1261fc;
                                    }
                                    r[3].ud[0] = 2;
                                    DC_FIELD(CFrame, attr.billboard, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                L1261fc:
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[11].uw[0])));
                                    r[3].ud[0] = 0x41;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 0x61;
                                        if (r[4].ud[0] != r[3].ud[0])
                                            goto L126254;
                                    }
                                    r[3].ud[0] = 3;
                                    DC_FIELD(CFrame, attr.billboard, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                    goto L126254;
                                }
                            }
                            r[3].ud[0] = 1;
                            DC_FIELD(CFrame, attr.lightsToAmbient, call.ram, r[12].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                            goto L126254;
                        }
                    }
                    r[3].ud[0] = 1;
                    DC_FIELD(CFrame, attr.zAlways, call.ram, r[12].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                    goto L126254;
                }
            }
            r[3].ud[0] = 2;
            DC_FIELD(CFrame, attr.drawFlags, call.ram, r[12].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(CFrame, collisionFlags, call.ram, r[12].uw[0]) = r[3].uw[0];
        L126254:
            r[11].ud[0] = sx(r[11].uw[0] + 0x1);
        L126258:
            if (r[10].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x125f6c))
                    return;
                goto L125f6c;
            }
        }
        if (r[16].ud[0] != 0)
        {
            r[17].ud[0] = sx(DC_FIELD(CFrame, child, call.ram, r[12].uw[0]));
            goto L12628c;
            for (;;)
            {
            L126274:
                r[4] = r[17];
                r[5] = r[16];
                recursed = true;
                if (call.callGuest(8, 0x125ef0, 0x126284)) // SetFrameAttr
                    return;
                if (call.recursionReturned(0x126284))
                    return;
            L126284:
                r[17].ud[0] = sx(DC_FIELD(CFrame, brother, call.ram, r[17].uw[0]));
            L12628c:
                if (r[17].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x126274))
                    return;
            }
        }
        lq(call.ram, (call.sp() + 0x20), &r[31]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.recursedReturn(recursed, {0x126284});
        return;
    }
    DC_RESUMES(0x125ef0, 0x125f30, 0x12617c, 0x125f6c, 0x126284, 0x126274);

    // SetDataBuffer(CDataAlloc2<1> *, int): it calls CDataAlloc_1_1690000_::Alloc64.
    DC_FUNCTION(0x125a90, "SetDataBuffer__FP14CDataAlloc2<1>i", int, SetDataBuffer, (Pointer<CDataAlloc2> a0, int a1))
    {
        int n1_1690000_Alloc64 = CDataAlloc_1_1690000_Alloc64(0x2ab080, a1);
        a0->base = n1_1690000_Alloc64;
        a0->size = a1;
        a0->used = 0;
        return n1_1690000_Alloc64;
    }
}
