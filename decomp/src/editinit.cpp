// The town editor's start (EditInit): its words left guest RAM for the native world (world.h: edStarted, edReady,
// edEffectBuffer, edEventFlag4, edIbox1Model, edClearedWord, edMessageBuilt, edInitOnce, debugMenuPickedAlt).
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
    DC_ROUTINE(0x182390, "LoadObjectParts__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18240c: goto L18240c;
        case 0x182454: goto L182454;
        case 0x1825a8: goto L1825a8;
        case 0x1825e4: goto L1825e4;
        case 0x1825bc: goto L1825bc;
        case 0x182624: goto L182624;
        case 0x182644: goto L182644;
        case 0x182658: goto L182658;
        case 0x182704: goto L182704;
        case 0x182764: goto L182764;
        case 0x18277c: goto L18277c;
        case 0x18279c: goto L18279c;
        case 0x1827bc: goto L1827bc;
        case 0x1827d0: goto L1827d0;
        case 0x182858: goto L182858;
        case 0x182488: goto L182488;
        default: break;
        }
        call.open(0xc00, saves);
        r[4].ud[0] = sx(world().editMapList);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xa260;
        DC_MEMBER(LoadObjectPartsFrame, objAnimes, call.ram, call.sp() + 0xa0) = r[4].uw[0] + r[1].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x660;
        DC_MEMBER(LoadObjectPartsFrame, partsEffects, call.ram, call.sp() + 0xb0) = r[4].uw[0] + r[1].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x2260;
        DC_MEMBER(LoadObjectPartsFrame, objTimers, call.ram, call.sp() + 0xc0) = r[4].uw[0] + r[1].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x3260;
        r[3].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        DC_MEMBER(LoadObjectPartsFrame, eventPoints, call.ram, call.sp() + 0xd0) = r[3].uw[0];
        r[5] = {};
        goto L182434;
        for (;;)
        {
        L18240c:
            r[4].ud[0] = sx(((r[5].uw[0] << 6) + call.sp()) + 0x120);
            r[3].ud[0] = sx(((r[5].uw[0] << 2) + call.sp()) + 0x2e0);
            word(call, r[3].uw[0]) = r[4].uw[0];
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L182434:
            r[3].ud[0] = sd(r[5].ud[0]) < 7 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18240c))
                return;
        }
        r[17] = {};
        r[18] = {};
        r[16] = {};
        goto L18246c;
        for (;;)
        {
        L182454:
            r[3].ud[0] = sx((((r[16].uw[0] << 3) + r[16].uw[0]) << 2) + call.sp());
            DC_MEMBER(LoadObjectPartsFrame, loaded[0].name[0], call.ram, r[3].uw[0] + 0x300) = static_cast<uint8_t>(0);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L18246c:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182454))
                return;
        }
        r[22] = {};
        r[16] = {};
        goto L182868;
        for (;;)
        {
        L182488:
            DC_MEMBER(LoadObjectPartsFrame, parentParts, call.ram, call.sp() + 0xe0) = 0;
            DC_MEMBER(LoadObjectPartsFrame, hasPts, call.ram, call.sp() + 0xf0) = 0;
            r[5].ud[0] = sx(world().editMapList);
            r[4].ud[0] = 0x2d8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[4].uw[0]);
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[20].ud[0] = sx((r[3].uw[0] + 0x5d18) + 0x7ff8);
            r[23] = {};
            DC_MEMBER(LoadObjectPartsFrame, partsNo, call.ram, call.sp() + 0x108) = r[16].uw[0];
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[4].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x3cb0;
                r[20].ud[0] = sx((r[5].uw[0] + r[3].uw[0]) + r[1].uw[0]);
                r[3].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[4].uw[0]);
                    r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0x4dc0;
                    r[20].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                }
                r[4].ud[0] = sx(DC_FIELD(MapPartsInfo, subKind, call.ram, r[20].uw[0]));
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L182864;
                        }
                    }
                    r[3].ud[0] = sx((r[17].uw[0] << 3) - r[17].uw[0]);
                    r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                    r[2].ud[0] = sx(w.edParts23);
                    r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    DC_MEMBER(LoadObjectPartsFrame, index, call.ram, call.sp() + 0x10c) = r[17].uw[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    goto L1825b0;
                }
                r[3].ud[0] = sx((r[18].uw[0] << 3) - r[18].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                r[2].ud[0] = sx(w.edParts1);
                r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                DC_MEMBER(LoadObjectPartsFrame, index, call.ram, call.sp() + 0x10c) = r[18].uw[0];
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            }
            else
            {
                r[3].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 5);
                r[19].ud[0] = sx(w.edBuildParts + r[3].uw[0]);
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d19bf0;
                r[5] = r[16];
                if (call.callGuest(8, 0x199fd0, 0x1825a8)) // CEditPartsInfo::GetPartsInfo
                    return;
            L1825a8:
                r[23] = r[2];
                DC_MEMBER(LoadObjectPartsFrame, index, call.ram, call.sp() + 0x10c) = r[16].uw[0];
            }
        L1825b0:
            r[21] = {};
            goto L182608;
        L1825bc:
            DC_MEMBER(LoadObjectPartsFrame, entryOffset, call.ram, call.sp() + 0x110) = ((r[21].uw[0] << 3) + r[21].uw[0]) << 2;
            r[2].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, entryOffset, call.ram, call.sp() + 0x110) + call.sp());
            r[4] = r[20];
            r[5].ud[0] = sx(r[2].uw[0] + 0x300);
            if (call.callGuest(8, 0x105420, 0x1825e4)) // strcmp
                return;
        L1825e4:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, loaded[0].parts, call.ram, (DC_MEMBER(LoadObjectPartsFrame, entryOffset, call.ram, call.sp() + 0x110) + call.sp()) + 0x320));
                DC_MEMBER(LoadObjectPartsFrame, parentParts, call.ram, call.sp() + 0xe0) = r[2].uw[0];
            }
            else
            {
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L182608:
                r[2].ud[0] = sd(r[21].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1825bc))
                        return;
                    goto L1825bc;
                }
            }
            r[4].ud[0] = sx(w.edPtsBuffer);
            r[5] = r[20];
            if (call.callGuest(8, 0x13e4e0, 0x182624)) // SearchPTS
                return;
        L182624:
            r[21] = r[2];
            if (r[21].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                DC_MEMBER(LoadObjectPartsFrame, hasPts, call.ram, call.sp() + 0xf0) = r[2].uw[0];
            }
            r[4] = r[19];
            if (call.callGuest(8, 0x19a8c0, 0x182644)) // CMapParts::Initialize
                return;
        L182644:
            if (r[23].ud[0] == 0)
            {
                r[6] = {};
                goto L182694;
                for (;;)
                {
                L182658:
                    r[5].ud[0] = sx(DC_FIELD(MapPartsInfo, subKind, call.ram, r[20].uw[0]));
                    r[4].ud[0] = sx(w.edBuildParts);
                    r[3].ud[0] = sx((r[6].uw[0] << 3) - r[6].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(CMapParts, partsKind, call.ram, ((((r[3].uw[0] << 2) - r[3].uw[0]) << 5) + r[4].uw[0]) + 0x118));
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        DC_MEMBER(LoadObjectPartsFrame, partsNo, call.ram, call.sp() + 0x108) = r[6].uw[0];
                        goto L1826a0;
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L182694:
                    r[2].ud[0] = sd(r[6].ud[0]) < 24 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x182658))
                        return;
                }
            }
        L1826a0:
            r[3].ud[0] = sx(DC_FIELD(MapPartsInfo, kind, call.ram, r[20].uw[0]));
            DC_FIELD(CMapParts, index, call.ram, r[19].uw[0]) = DC_MEMBER(LoadObjectPartsFrame, index, call.ram, call.sp() + 0x10c);
            DC_FIELD(CMapParts, category, call.ram, r[19].uw[0]) = r[3].uw[0];
            DC_FIELD(CMapParts, partsNo, call.ram, r[19].uw[0]) = DC_MEMBER(LoadObjectPartsFrame, partsNo, call.ram, call.sp() + 0x108);
            DC_FIELD(CMapParts, partsKind, call.ram, r[19].uw[0]) = DC_FIELD(MapPartsInfo, subKind, call.ram, r[20].uw[0]);
            f[0] = DC_FIELD(MapPartsInfo, float264, call.ram, r[20].uw[0]);
            DC_FIELD(CMapParts, liftY, call.ram, r[19].uw[0]) = f[0];
            DC_FIELD(CMapParts, word114, call.ram, r[19].uw[0]) = DC_FIELD(MapPartsInfo, arg240, call.ram, r[20].uw[0]);
            r[2].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, hasPts, call.ram, call.sp() + 0xf0));
            if (r[2].ud[0] != 0)
            {
                r[4] = r[19];
                r[5] = r[21];
                r[6] = r[20];
                r[7].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, objAnimes, call.ram, call.sp() + 0xa0));
                r[8].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, partsEffects, call.ram, call.sp() + 0xb0));
                r[9].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, objTimers, call.ram, call.sp() + 0xc0));
                r[10].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, eventPoints, call.ram, call.sp() + 0xd0));
                r[11].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, parentParts, call.ram, call.sp() + 0xe0));
                if (call.callGuest(8, 0x1828b0, 0x182704)) // LoadPTS
                    return;
            L182704:
                r[30] = r[2];
            }
            else
            {
                if (r[23].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d30000;
                    r[1].ud[0] = 0x1d30000;
                    r[30].ud[0] = sx(ePartsInfoBuff(call.ram).base + (ePartsInfoBuff(call.ram).used << 4));
                    r[3].ud[0] = sx(((((r[16].uw[0] << 3) + r[16].uw[0]) << 3) + r[16].uw[0]) << 2);
                    r[2].ud[0] = sx(world().editMapList + r[3].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0x2150;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5] = r[30];
                    if (call.callGuest(8, 0x189570, 0x182764)) // EdInitToEPInfo
                        return;
                L182764:
                    r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) + 0x1);
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d331b0;
                    if (call.callGuest(8, 0x1278a0, 0x18277c)) // CDataAlloc2::Alloc
                        return;
                }
            L18277c:
                r[4] = r[19];
                r[5] = r[20];
                r[6].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, objAnimes, call.ram, call.sp() + 0xa0));
                r[7].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, partsEffects, call.ram, call.sp() + 0xb0));
                r[8].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, objTimers, call.ram, call.sp() + 0xc0));
                r[9].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, eventPoints, call.ram, call.sp() + 0xd0));
                if (call.callGuest(8, 0x183010, 0x18279c)) // LoadPTS
                    return;
            }
        L18279c:
            if (r[23].ud[0] != 0)
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d19bf0;
                r[5] = r[16];
                r[6] = r[30];
                if (call.callGuest(8, 0x19a740, 0x1827bc)) // CEditPartsInfo::Initialize
                    return;
            }
        L1827bc:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19bf0;
            r[5].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, partsNo, call.ram, call.sp() + 0x108));
            if (call.callGuest(8, 0x199fd0, 0x1827d0)) // CEditPartsInfo::GetPartsInfo
                return;
        L1827d0:
            DC_FIELD(CMapParts, partsInfo, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMapParts, frames[3], call.ram, r[19].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_FIELD(CMapParts, lastLodFrame, call.ram, r[19].uw[0]) = r[3].uw[0];
            }
            else
            {
                r[3].ud[0] = sx(DC_FIELD(CMapParts, frames[2], call.ram, r[19].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(CMapParts, lastLodFrame, call.ram, r[19].uw[0]) = r[3].uw[0];
                    goto L18282c;
                }
                r[3].ud[0] = sx(DC_FIELD(CMapParts, frames[1], call.ram, r[19].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(CMapParts, lastLodFrame, call.ram, r[19].uw[0]) = r[3].uw[0];
                    goto L18282c;
                }
                r[3].ud[0] = sx(DC_FIELD(CMapParts, frames[0], call.ram, r[19].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(CMapParts, lastLodFrame, call.ram, r[19].uw[0]) = r[3].uw[0];
                }
            }
        L18282c:
            r[3].ud[0] = sx(DC_MEMBER(LoadObjectPartsFrame, parentParts, call.ram, call.sp() + 0xe0));
            if (r[3].ud[0] == 0)
            {
                r[21].ud[0] = sx(((r[22].uw[0] << 3) + r[22].uw[0]) << 2);
                r[2].ud[0] = sx(r[21].uw[0] + call.sp());
                r[4].ud[0] = sx(r[2].uw[0] + 0x300);
                r[5] = r[20];
                if (call.callGuest(8, 0x105568, 0x182858)) // strcpy
                    return;
            L182858:
                r[3].ud[0] = sx(r[21].uw[0] + call.sp());
                DC_MEMBER(LoadObjectPartsFrame, loaded[0].parts, call.ram, r[3].uw[0] + 0x320) = r[19].uw[0];
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            }
        L182864:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L182868:
            r[3].ud[0] = sd(r[16].ud[0]) < 46 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x182488))
                return;
        }
        call.close(0xc00, saves);
    }
    DC_RESUMES(0x182390, 0x18240c, 0x182454, 0x1825a8, 0x1825e4, 0x1825bc, 0x182624, 0x182644, 0x182658, 0x182704,
               0x182764, 0x18277c, 0x18279c, 0x1827bc, 0x1827d0, 0x182858, 0x182488);

    // void EditPartsObjectOnOff(): every part of the parts info (CEditPartsInfo::GetNextParts from -1) switched on or
    // off by its info (EdPartsObjectOnOff on edBuildParts), then the ground's request check (CEditGround at
    // editGround).
    DC_ROUTINE(0x17ddb0, "EditPartsObjectOnOff__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17ddd0: goto L17ddd0;
        case 0x17ddf0: goto L17ddf0;
        case 0x17de1c: goto L17de1c;
        case 0x17de30: goto L17de30;
        case 0x17dddc: goto L17dddc;
        case 0x17de48: goto L17de48;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x19a210, 0x17ddd0)) // CEditPartsInfo::GetNextParts
            return;
    L17ddd0:
        r[16] = r[2];
        goto L17de34;
        for (;;)
        {
        L17dddc:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19bf0;
            r[5] = r[16];
            if (call.callGuest(8, 0x199fd0, 0x17ddf0)) // CEditPartsInfo::GetPartsInfo
                return;
        L17ddf0:
            r[4].ud[0] = sx((r[16].uw[0] << 3) - r[16].uw[0]);
            r[3].ud[0] = sx(w.edBuildParts);
            r[4].ud[0] = sx(r[3].uw[0] + (((r[4].uw[0] << 2) - r[4].uw[0]) << 5));
            r[5] = r[2];
            r[6] = {};
            if (call.callGuest(8, 0x1850a0, 0x17de1c)) // EdPartsObjectOnOff
                return;
        L17de1c:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19bf0;
            r[5] = r[16];
            if (call.callGuest(8, 0x19a210, 0x17de30)) // CEditPartsInfo::GetNextParts
                return;
        L17de30:
            r[16] = r[2];
        L17de34:
            if (sd(r[16].ud[0]) < 0)
                break;
            if (call.checkpoint(32, 0x17dddc))
                return;
        }
        r[4].ud[0] = sx(world().editGround);
        if (call.callGuest(8, 0x1a5fe0, 0x17de48)) // CEditGround::RequestCheck
            return;
    L17de48:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x17ddb0, 0x17ddd0, 0x17ddf0, 0x17de1c, 0x17de30, 0x17dddc, 0x17de48);

    // void BufferAllClear(): the data buffers cleared (visual, motion, texture, water, various, active).
    DC_ROUTINE(0x125bc0, "BufferAllClear__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x125bf8: goto L125bf8;
        case 0x125c30: goto L125c30;
        case 0x125c68: goto L125c68;
        case 0x125ca0: goto L125ca0;
        case 0x125cd8: goto L125cd8;
        case 0x125d0c: goto L125d0c;
        case 0x125d38: goto L125d38;
        case 0x125d6c: goto L125d6c;
        case 0x125d84: goto L125d84;
        case 0x125dc0: goto L125dc0;
        case 0x125dd8: goto L125dd8;
        case 0x125de8: goto L125de8;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1c70000;
        dataAllocCount(call.ram).count = 0;
        r[1].ud[0] = 0x1c70000;
        r[2].ud[0] = sx(dataAllocCount(call.ram).count);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x2b0000;
        r[2].ud[0] = sx(0x2ab080u + r[3].uw[0]);
        r[4] = {};
        goto L125c04;
        for (;;)
        {
        L125bf8:
            sq(call.ram, r[2].uw[0], &r[0]); // the zero register
            r[2].ud[0] = sx(r[2].uw[0] + 0x10);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L125c04:
            r[3].ud[0] = 0x190000;
            r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0] | 0xc990) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x125bf8))
                return;
        }
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[2].ud[0] = 0x90000;
        r[5].ud[0] = r[2].ud[0] | 0x27c0;
        if (call.callGuest(8, 0x127a00, 0x125c30)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125c30:
        r[1].ud[0] = 0x2b0000;
        visualData(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x90000;
        r[2].ud[0] = r[2].ud[0] | 0x27c0;
        r[1].ud[0] = 0x2b0000;
        visualData(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x2b0000;
        visualData(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[2].ud[0] = 0x30000;
        r[5].ud[0] = r[2].ud[0] | 0xd40;
        if (call.callGuest(8, 0x127a00, 0x125c68)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125c68:
        r[1].ud[0] = 0x2b0000;
        motionData(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x30000;
        r[2].ud[0] = r[2].ud[0] | 0xd40;
        r[1].ud[0] = 0x2b0000;
        motionData(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x2b0000;
        motionData(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[2].ud[0] = 0x40000;
        r[5].ud[0] = r[2].ud[0] | 0x93e0;
        if (call.callGuest(8, 0x127a00, 0x125ca0)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125ca0:
        r[1].ud[0] = 0x2b0000;
        textureData(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x40000;
        r[2].ud[0] = r[2].ud[0] | 0x93e0;
        r[1].ud[0] = 0x2b0000;
        textureData(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x2b0000;
        textureData(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x5f90;
        if (call.callGuest(8, 0x127a00, 0x125cd8)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125cd8:
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] | 0x5f90;
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[5].ud[0] = 0x61a8;
        if (call.callGuest(8, 0x127a00, 0x125d0c)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125d0c:
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).base = r[2].uw[0];
        r[5].ud[0] = 0x61a8;
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).size = r[5].uw[0];
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        if (call.callGuest(8, 0x127a00, 0x125d38)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125d38:
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).base = r[2].uw[0];
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).size = 0x61a8;
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x86a0;
        if (call.callGuest(8, 0x127a00, 0x125d6c)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125d6c:
        world().readBuffer = r[2].uw[0];
        r[2].ud[0] = sx(0);
        goto L125d84; // (the original's: the Alloc64 after it is never run)
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x127a00, 0x125d84)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125d84:
        r[1].ud[0] = 0x1c70000;
        packetWorkBuffer(call.ram).base = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        packetWorkBuffer(call.ram).size = 0x1000u;
        r[2].ud[0] = 0x1c70000;
        world().workBuffer = 0x1c74990;
        r[2].ud[0] = sx(world().workBuffer);
        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
        goto L125de8;
        r[5].ud[0] = 0xc350;
        if (call.callGuest(8, 0x127a00, 0x125dc0)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125dc0:
        r[16] = r[2];
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[5].ud[0] = 0xc350;
        if (call.callGuest(8, 0x127a00, 0x125dd8)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125dd8:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x12c720, 0x125de8)) // MGInitVif1Packet
            return;
    L125de8:
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).used = 0;
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).used = 0;
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).used = 0;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x125bc0, 0x125bf8, 0x125c30, 0x125c68, 0x125ca0, 0x125cd8, 0x125d0c, 0x125d38, 0x125d6c, 0x125d84,
               0x125dc0, 0x125dd8, 0x125de8);

    // void InitializeDataBuffer(): the data buffers set up in the global buffer.
    DC_ROUTINE(0x125990, "InitializeDataBuffer__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1259cc: goto L1259cc;
        case 0x1259e0: goto L1259e0;
        case 0x125a14: goto L125a14;
        case 0x125a44: goto L125a44;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1c70000;
        dataAllocCount(call.ram).count = 0;
        r[1].ud[0] = 0x1c70000;
        r[2].ud[0] = sx(dataAllocCount(call.ram).count);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x2b0000;
        r[2].ud[0] = 0x2ab080;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5] = {};
        r[2].ud[0] = 0x19c0000;
        r[6].ud[0] = r[2].ud[0] | 0x9900;
        if (call.callGuest(8, 0x103568, 0x1259cc)) // memset
            return;
    L1259cc:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x127a00, 0x1259e0)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L1259e0:
        r[4] = r[2];
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).base = r[4].uw[0];
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).size = 0xa;
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[5].ud[0] = 0x61a8;
        if (call.callGuest(8, 0x127a00, 0x125a14)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125a14:
        r[4] = r[2];
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).base = r[4].uw[0];
        r[5].ud[0] = 0x61a8;
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).size = r[5].uw[0];
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).used = 0;
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        if (call.callGuest(8, 0x127a00, 0x125a44)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125a44:
        r[4] = r[2];
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).base = r[4].uw[0];
        r[3].ud[0] = 0x61a8;
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).size = r[3].uw[0];
        r[1].ud[0] = 0x2b0000;
        waterData(call.ram).used = 0;
        r[1].ud[0] = 0x2b0000;
        activeData0(call.ram).used = 0;
        r[1].ud[0] = 0x2b0000;
        activeData1(call.ram).used = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x125990, 0x1259cc, 0x1259e0, 0x125a14, 0x125a44);

    // void EdLoadMainChara(char *, char *, CDataAlloc2<1> *): the town's character loaded (its model and motions).
    DC_ROUTINE(0x181480, "EdLoadMainChara__FPcPcP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1814c4: goto L1814c4;
        case 0x1814d4: goto L1814d4;
        case 0x181508: goto L181508;
        case 0x1814e0: goto L1814e0;
        case 0x181534: goto L181534;
        case 0x18155c: goto L18155c;
        case 0x181568: goto L181568;
        case 0x18158c: goto L18158c;
        case 0x1815ac: goto L1815ac;
        default: break;
        }
        call.open(0xa0, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = 0x1d40000;
            r[17].ud[0] = 0x1d3a060;
            r[1].ud[0] = 0x1d40000;
            charaBuffer(call.ram).used = 0;
        }
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1814c4)) // LoadFile
            return;
    L1814c4:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        if (call.callGuest(8, 0x139cc0, 0x1814d4)) // CMainChara::Initialize
            return;
    L1814d4:
        r[16] = {};
        goto L18150c;
        for (;;)
        {
        L1814e0:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1d30000;
            r[2].ud[0] = 0x1d37450;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x181508)) // CTexAnimeData::Initialize
                return;
        L181508:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L18150c:
            r[2].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1814e0))
                return;
        }
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        r[2].ud[0] = 0x1d30000;
        r[5].ud[0] = 0x1d37450;
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x137ff0, 0x181534)) // CCharacter::InitializeTexAnime
            return;
    L181534:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = r[18];
        r[7] = r[17];
        r[8].ud[0] = 8;
        r[9] = r[17];
        r[10] = {};
        if (call.callGuest(8, 0x139850, 0x18155c)) // CCharacter::LoadPackData2
            return;
    L18155c:
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x127d40, 0x181568)) // C::__ct
            return;
    L181568:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x48) = static_cast<uint8_t>(0);
        r[6].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x4c) = static_cast<uint8_t>(r[6].uw[0]);
        r[1].ud[0] = 0x1d30000;
        r[4].ud[0] = sx(townMainChara(call.ram).chara.rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x18158c)) // C::SetAttr
            return;
    L18158c:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d331c0;
        if (call.callGuest(8, 0x138fb0, 0x1815ac)) // CCharacter::SetPosition
            return;
    L1815ac:
        r[3].ud[0] = 0x1d30000;
        r[3].ud[0] = 0x1d331c0;
        w.edChara = r[3].uw[0];
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x181480, 0x1814c4, 0x1814d4, 0x181508, 0x1814e0, 0x181534, 0x18155c, 0x181568, 0x18158c, 0x1815ac);

    // int EdLoadVillager(unsigned int *, char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded (its model,
    // motions and script).
    DC_ROUTINE(0x1860c0, "EdLoadVillager__FPUiPcP12CNPCharacterP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1860fc: goto L1860fc;
        case 0x186110: goto L186110;
        case 0x186128: goto L186128;
        case 0x186144: goto L186144;
        case 0x186164: goto L186164;
        case 0x186190: goto L186190;
        case 0x1861a8: goto L1861a8;
        case 0x1861c8: goto L1861c8;
        case 0x186238: goto L186238;
        case 0x186250: goto L186250;
        default: break;
        }
        call.open(0x120, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16].ud[0] = sx(DC_FIELD(CNPCharacter, textureGroup, call.ram, r[6].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x105568, 0x1860fc)) // strcpy
            return;
    L1860fc:
        DC_FIELD(CNPCharacter, textureGroup, call.ram, r[18].uw[0]) = r[16].uw[0];
        r[4].ud[0] = sx(r[18].uw[0] + 0x1448);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x105568, 0x186110)) // strcpy
            return;
    L186110:
        r[4] = r[20];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b0b8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x186128)) // GetPackFile
            return;
    L186128:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b0b8;
            if (call.callGuest(8, 0x105058, 0x186144)) // sprintf
                return;
        L186144:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b078;
            r[6] = r[19];
            if (call.callGuest(8, 0x105058, 0x186164)) // sprintf
                return;
        }
    L186164:
        r[4] = r[18];
        r[5] = r[20];
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7] = r[17];
        r[8] = r[16];
        r[9] = r[17];
        r[10] = {};
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData2, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[18].uw[0]) + 0xbc));
        if (call.callGuest(8, r[25].uw[0], 0x186190))
            return;
    L186190:
        r[2].ud[0] = sx(DC_FIELD(CNPCharacter, rootFrame, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x127d40, 0x1861a8)) // C::__ct
                return;
        L1861a8:
            DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0xa8) = static_cast<uint8_t>(0);
            r[6].ud[0] = 1;
            DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0xac) = static_cast<uint8_t>(r[6].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CNPCharacter, rootFrame, call.ram, r[18].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0xa0);
            r[7].ud[0] = 4;
            if (call.callGuest(8, 0x128b50, 0x1861c8)) // C::SetAttr
                return;
        }
    L1861c8:
        r[3].ud[0] = 1;
        DC_FIELD(CNPCharacter, on, call.ram, r[18].uw[0]) = r[3].uw[0];
        DC_FIELD(CNPCharacter, fadeStep, call.ram, r[18].uw[0]) = 8;
        r[2].ud[0] = sx(w.mapNo);
        r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            DC_FIELD(CNPCharacter, on, call.ram, r[18].uw[0]) = r[3].uw[0];
            DC_FIELD(CNPCharacter, homeReady, call.ram, r[18].uw[0]) = r[3].uw[0];
            DC_FIELD(CNPCharacter, talkVariants, call.ram, r[18].uw[0]) = 0;
            DC_FIELD(CNPCharacter, fade, call.ram, r[18].uw[0]) = 0x43000000;
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2699d0;
            r[5].ud[0] = sx(call.sp() + 0x100);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x2699e0;
            r[3].ud[0] = sx(call.sp() + 0x110);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4] = r[18];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[18].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x186238))
                return;
        L186238:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[18].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x186250))
                return;
        L186250:
            DC_FIELD(CNPCharacter, motionNo, call.ram, r[18].uw[0]) = 0;
            DC_FIELD(CNPCharacter, motionFlags, call.ram, r[18].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CNPCharacter, motionOverride, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
        DC_FIELD(CNPCharacter, textureGroup, call.ram, r[18].uw[0]) = r[16].uw[0];
        r[2].ud[0] = 1;
        call.close(0x120, saves);
    }
    DC_RESUMES(0x1860c0, 0x1860fc, 0x186110, 0x186128, 0x186144, 0x186164, 0x186190, 0x1861a8, 0x1861c8, 0x186238,
               0x186250);

    // void EdLoadVillager(char *, CNPCharacter *, CDataAlloc2<1> *): a villager loaded by name.
    DC_ROUTINE(0x186290, "EdLoadVillager__FPcP12CNPCharacterP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1862dc: goto L1862dc;
        case 0x1862f8: goto L1862f8;
        case 0x186310: goto L186310;
        case 0x186330: goto L186330;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
            if (r[2].ud[0] != 0)
                goto L1862d0;
        }
        r[2] = {};
        goto L18633c;
    L1862d0:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1777d0, 0x1862dc)) // GetEditDataDir
            return;
    L1862dc:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b0a8;
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7] = r[18];
        if (call.callGuest(8, 0x105058, 0x1862f8)) // sprintf
            return;
    L1862f8:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x186310)) // LoadFile2
            return;
    L186310:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().readBuffer);
            r[5] = r[18];
            r[6] = r[17];
            r[7] = r[16];
            if (call.callGuest(8, 0x1860c0, 0x186330)) // EdLoadVillager
                return;
        L186330:
        }
        else
        {
            r[2] = {};
        }
    L18633c:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x186290, 0x1862dc, 0x1862f8, 0x186310, 0x186330);

    // void EdInitVilagerPosition(CNPCharacter *, VILLAGER_INFO *, CEditGround *, float (*)[4]): a villager placed on
    // the ground (its position, its angle, its route).
    DC_ROUTINE(0x186510, "EdInitVilagerPosition__FP12CNPCharacterP13VILLAGER_INFOP11CEditGroundPA4_f", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x186568: goto L186568;
        case 0x1865a4: goto L1865a4;
        case 0x1865e0: goto L1865e0;
        case 0x1865f0: goto L1865f0;
        case 0x186600: goto L186600;
        case 0x186630: goto L186630;
        case 0x186658: goto L186658;
        case 0x186678: goto L186678;
        case 0x186574: goto L186574;
        case 0x1866a4: goto L1866a4;
        case 0x1866d0: goto L1866d0;
        case 0x1866e4: goto L1866e4;
        case 0x1866f4: goto L1866f4;
        case 0x186720: goto L186720;
        case 0x186750: goto L186750;
        case 0x1867b8: goto L1867b8;
        case 0x1867ac: goto L1867ac;
        case 0x1867fc: goto L1867fc;
        case 0x186860: goto L186860;
        case 0x1868ac: goto L1868ac;
        case 0x18686c: goto L18686c;
        case 0x1868c8: goto L1868c8;
        case 0x186908: goto L186908;
        case 0x186920: goto L186920;
        case 0x186944: goto L186944;
        case 0x186960: goto L186960;
        case 0x1869ac: goto L1869ac;
        case 0x1869c8: goto L1869c8;
        case 0x186928: goto L186928;
        case 0x1867f0: goto L1867f0;
        case 0x186a28: goto L186a28;
        case 0x186a58: goto L186a58;
        case 0x186a30: goto L186a30;
        case 0x186a98: goto L186a98;
        case 0x186aa8: goto L186aa8;
        case 0x186ae4: goto L186ae4;
        case 0x186b00: goto L186b00;
        case 0x186b3c: goto L186b3c;
        case 0x186b58: goto L186b58;
        case 0x186bb8: goto L186bb8;
        case 0x186bec: goto L186bec;
        case 0x186bfc: goto L186bfc;
        case 0x186c0c: goto L186c0c;
        case 0x186c3c: goto L186c3c;
        case 0x186c68: goto L186c68;
        case 0x186c88: goto L186c88;
        case 0x186a6c: goto L186a6c;
        case 0x186cbc: goto L186cbc;
        default: break;
        }
        call.open(0x210, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[30] = r[7];
        r[3].ud[0] = sx(w.mapNo);
        r[1].ud[0] = sd(r[3].ud[0]) < 11 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x185780, 0x186568)) // RestoreVillagerInfo
                return;
        L186568:
            r[19] = {};
            goto L186684;
            for (;;)
            {
            L186574:
                r[23].ud[0] = 1;
                r[3].ud[0] = sx(((r[19].uw[0] << 3) + r[19].uw[0]) << 4);
                r[20].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[5].ud[0] = sx(DC_FIELD(VillagerInfo, number, call.ram, r[20].uw[0]));
                if (sd(r[5].ud[0]) >= 0)
                {
                    r[4] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x1a2d10, 0x1865a4)) // CEditGround::GetPeoplePos
                        return;
                L1865a4:
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = 0;
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = 0;
                        r[3].ud[0] = sx(call.sp() + 0x10c);
                        f[0] = DC_MEMBER(EdInitVilagerPositionFrame, peoplePos.w, call.ram, r[3].uw[0]);
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = f[0];
                        DC_MEMBER(EdInitVilagerPositionFrame, peoplePos.w, call.ram, r[3].uw[0]) = 0x3f800000;
                        r[2] = r[23];
                        DC_FIELD(VillagerInfo, placed, call.ram, r[20].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xe0);
                        r[5].ud[0] = sx(call.sp() + 0x100);
                        if (call.callGuest(8, 0x121830, 0x1865e0)) // sceVu0CopyVector
                            return;
                    L1865e0:
                        r[4].ud[0] = sx(r[20].uw[0] + 0x70);
                        r[5].ud[0] = sx(call.sp() + 0xe0);
                        if (call.callGuest(8, 0x121830, 0x1865f0)) // sceVu0CopyVector
                            return;
                    L1865f0:
                        r[4].ud[0] = sx(r[20].uw[0] + 0x80);
                        r[5].ud[0] = sx(call.sp() + 0xf0);
                        if (call.callGuest(8, 0x121830, 0x186600)) // sceVu0CopyVector
                            return;
                    L186600:
                    }
                    else
                    {
                        r[23] = {};
                    }
                    r[3].ud[0] = sx((r[19].uw[0] << 5) + r[19].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] + (r[3].uw[0] << 2));
                    r[21].ud[0] = sx(r[2].uw[0] << 5);
                    r[22].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                    r[4] = r[22];
                    if (call.callGuest(8, 0x156350, 0x186630)) // CNPCharacter::ClearSeq
                        return;
                L186630:
                    r[3] = r[22];
                    DC_FIELD(CNPCharacter, talkVariants, call.ram, r[3].uw[0]) = 0;
                    r[2].ud[0] = sx(DC_FIELD(VillagerInfo, number, call.ram, r[20].uw[0]));
                    DC_FIELD(CNPCharacter, talkInfo, call.ram, r[3].uw[0]) = r[2].uw[0];
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0xe0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[22].uw[0]) + 0x14));
                    if (call.callGuest(8, r[25].uw[0], 0x186658))
                        return;
                L186658:
                    r[4] = r[22];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[22].uw[0]) + 0x30));
                    if (call.callGuest(8, r[25].uw[0], 0x186678))
                        return;
                L186678:
                    r[3] = r[22];
                    DC_FIELD(CNPCharacter, homeReady, call.ram, r[3].uw[0]) = r[23].uw[0];
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L186684:
                r[3].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x186574))
                    return;
            }
        }
        else
        {
            r[20] = {};
            goto L1866a8;
            for (;;)
            {
            L1866a4:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1866a8:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(VillagerInfo, name[0], call.ram, r[17].uw[0] + (((r[20].uw[0] << 3) + r[20].uw[0]) << 4))));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1866a4))
                    return;
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x185780, 0x1866d0)) // RestoreVillagerInfo
                return;
        L1866d0:
            r[21].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 1));
            r[2].ud[0] = sx(r[20].uw[0] - r[21].uw[0]);
            DC_MEMBER(EdInitVilagerPositionFrame, toPlace, call.ram, call.sp() + 0xa0) = r[2].uw[0];
            if (call.callGuest(8, 0x1046f8, 0x1866e4)) // rand
                return;
        L1866e4:
            DC_MEMBER(EdInitVilagerPositionFrame, seed, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            r[19] = {};
            goto L18670c;
            for (;;)
            {
            L1866f4:
                r[2].ud[0] = sx((((r[19].uw[0] << 3) + r[19].uw[0]) << 4) + r[17].uw[0]);
                DC_FIELD(VillagerInfo, placed, call.ram, r[2].uw[0]) = 0;
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L18670c:
                r[2].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1866f4))
                    return;
            }
            goto L186724;
            for (;;)
            {
            L186720:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L186724:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(VillagerInfo, name[0], call.ram, r[17].uw[0] + (((r[20].uw[0] << 3) + r[20].uw[0]) << 4))));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x186720))
                    return;
            }
            r[20] = {};
            r[19] = {};
            goto L186798;
            for (;;)
            {
            L186750:
                r[3].ud[0] = sx((((r[19].uw[0] << 3) + r[19].uw[0]) << 4) + r[17].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x40);
                r[2].ud[0] = sx(DC_FIELD(VillagerInfo, placed, call.ram, r[3].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(VillagerInfo, walks, call.ram, r[3].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                        r[2].ud[0] = 1;
                        DC_MEMBER(VillagerInfo, placed, call.ram, r[4].uw[0]) = r[2].uw[0];
                        r[1].ud[0] = sd(r[20].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                            goto L1867d8;
                    }
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L186798:
                r[2].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x186750))
                    return;
            }
            goto L1867d8;
            for (;;)
            {
            L1867ac:
                r[4] = r[17];
                if (call.callGuest(8, 0x185d50, 0x1867b8)) // GetRandomVillager
                    return;
            L1867b8:
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(((r[3].uw[0] + r[2].uw[0]) << 4) + r[17].uw[0]);
                DC_FIELD(VillagerInfo, placed, call.ram, r[2].uw[0]) = r[4].uw[0];
                DC_FIELD(VillagerInfo, walks, call.ram, r[2].uw[0]) = 0;
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1867d8:
                r[2].ud[0] = sd(r[20].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1867ac))
                    return;
            }
            r[20] = {};
            goto L186a0c;
        L1867f0:
            r[4] = r[17];
            if (call.callGuest(8, 0x185e40, 0x1867fc)) // GetRandomMoveVillager
                return;
        L1867fc:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4].ud[0] = 1;
                r[22].ud[0] = sx(((r[2].uw[0] << 3) + r[2].uw[0]) << 4);
                r[3].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
                DC_MEMBER(EdInitVilagerPositionFrame, placedFlag, call.ram, call.sp() + 0xd0) = r[3].uw[0] + 0x40;
                DC_FIELD(VillagerInfo, placed, call.ram, r[3].uw[0]) = r[4].uw[0];
                r[2].ud[0] = sx(r[3].uw[0] + 0x54);
                DC_MEMBER(EdInitVilagerPositionFrame, walksFlag, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                DC_FIELD(VillagerInfo, walks, call.ram, r[3].uw[0]) = r[4].uw[0];
                r[23] = {};
                r[21] = {};
                if (r[30].ud[0] != 0)
                {
                    r[2] = r[21];
                    r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                    r[2].ud[0] = sx((r[2].uw[0] << 4) + call.sp());
                    r[4].ud[0] = sx(r[2].uw[0] + 0x110);
                    r[5] = r[30];
                    if (call.callGuest(8, 0x121830, 0x186860)) // sceVu0CopyVector
                        return;
                }
            L186860:
                r[19] = {};
                goto L1868b0;
                for (;;)
                {
                L18686c:
                    r[2].ud[0] = sx(DC_MEMBER(VillagerInfo, walks, call.ram, DC_MEMBER(EdInitVilagerPositionFrame, walksFlag, call.ram, call.sp() + 0xc0)));
                    if (r[2].ud[0] != 0)
                    {
                        r[2] = r[21];
                        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                        r[3].ud[0] = sx((r[2].uw[0] << 4) + call.sp());
                        r[2].ud[0] = sx(r[17].uw[0] + (((r[19].uw[0] << 3) + r[19].uw[0]) << 4));
                        r[4].ud[0] = sx(r[3].uw[0] + 0x110);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x70);
                        if (call.callGuest(8, 0x121830, 0x1868ac)) // sceVu0CopyVector
                            return;
                    }
                L1868ac:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L1868b0:
                    r[2].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x18686c))
                        return;
                }
                r[19] = {};
                goto L1868dc;
                for (;;)
                {
                L1868c8:
                    r[3].ud[0] = 0x43480000;
                    r[2].ud[0] = sx((r[19].uw[0] << 4) + call.sp());
                    word(call, r[2].uw[0] + 0x11c) = r[3].uw[0];
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L1868dc:
                    r[2].ud[0] = sd(r[19].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1868c8))
                        return;
                }
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[19].ud[0] = sx(call.sp() + 0x1dc);
                DC_MEMBER(EdInitVilagerPositionFrame, partPos.w, call.ram, r[19].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
                r[4] = r[16];
                r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[2].uw[0]));
                if (call.callGuest(8, 0x1a1880, 0x186908)) // CEditGround::GetPartsObject
                    return;
            L186908:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x1d0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                    if (call.callGuest(8, 0x121830, 0x186920)) // sceVu0CopyVector
                        return;
                L186920:
                    r[2].ud[0] = 0x43480000;
                    DC_MEMBER(EdInitVilagerPositionFrame, partPos.w, call.ram, r[19].uw[0]) = r[2].uw[0];
                }
            L186928:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x1c0);
                r[6].ud[0] = sx(call.sp() + 0x110);
                r[7] = r[21];
                r[8].ud[0] = sx(call.sp() + 0x1d0);
                if (call.callGuest(8, 0x1a26d0, 0x186944)) // CEditGround::GetRandomPlanePos
                    return;
            L186944:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x70);
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    if (call.callGuest(8, 0x121830, 0x186960)) // sceVu0CopyVector
                        return;
                L186960:
                }
                else
                {
                    f[1] = DC_MEMBER(EdInitVilagerPositionFrame, partPos.w, call.ram, r[19].uw[0]);
                    r[2].ud[0] = 0x43fa0000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1869dc;
                    }
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(EdInitVilagerPositionFrame, partPos.w, call.ram, r[19].uw[0]) = r[2].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    r[6].ud[0] = sx(call.sp() + 0x110);
                    r[7] = r[21];
                    r[8].ud[0] = sx(call.sp() + 0x1d0);
                    if (call.callGuest(8, 0x1a26d0, 0x1869ac)) // CEditGround::GetRandomPlanePos
                        return;
                L1869ac:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
                        r[4].ud[0] = sx(r[2].uw[0] + 0x70);
                        r[5].ud[0] = sx(call.sp() + 0x1c0);
                        if (call.callGuest(8, 0x121830, 0x1869c8)) // sceVu0CopyVector
                            return;
                    L1869c8:
                        goto L1869f8;
                    }
                    r[23].ud[0] = 1;
                    goto L1869f8;
                L1869dc:
                    r[2].ud[0] = 0x42c80000;
                    f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
                    DC_MEMBER(EdInitVilagerPositionFrame, partPos.w, call.ram, r[19].uw[0]) = f[0];
                    if (call.checkpoint(32, 0x186928))
                        return;
                    goto L186928;
                }
            L1869f8:
                if (r[23].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(EdInitVilagerPositionFrame, placedFlag, call.ram, call.sp() + 0xd0));
                    DC_MEMBER(VillagerInfo, placed, call.ram, r[2].uw[0]) = 0;
                }
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L186a0c:
                r[2].ud[0] = sd(r[20].ud[0]) < sd(sx(DC_MEMBER(EdInitVilagerPositionFrame, toPlace, call.ram, call.sp() + 0xa0))) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1867f0))
                        return;
                    goto L1867f0;
                }
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x185d50, 0x186a28)) // GetRandomVillager
                return;
        L186a28:
            goto L186a58;
            for (;;)
            {
            L186a30:
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(((r[3].uw[0] + r[2].uw[0]) << 4) + r[17].uw[0]);
                DC_FIELD(VillagerInfo, placed, call.ram, r[2].uw[0]) = 1;
                DC_FIELD(VillagerInfo, walks, call.ram, r[2].uw[0]) = 0;
                r[4] = r[17];
                if (call.callGuest(8, 0x185d50, 0x186a58)) // GetRandomVillager
                    return;
            L186a58:
                if (sd(r[2].ud[0]) < 0)
                    break;
                if (call.checkpoint(32, 0x186a30))
                    return;
            }
            r[19] = {};
            goto L186ca4;
            for (;;)
            {
            L186a6c:
                r[20].ud[0] = sx(r[17].uw[0] + (((r[19].uw[0] << 3) + r[19].uw[0]) << 4));
                r[2].ud[0] = sx(DC_FIELD(VillagerInfo, placed, call.ram, r[20].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x1e0);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x70);
                    if (call.callGuest(8, 0x121830, 0x186a98)) // sceVu0CopyVector
                        return;
                L186a98:
                    r[4].ud[0] = sx(call.sp() + 0x1f0);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x80);
                    if (call.callGuest(8, 0x121830, 0x186aa8)) // sceVu0CopyVector
                        return;
                L186aa8:
                    r[21] = {};
                    r[4].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[20].uw[0]));
                    if (sd(r[4].ud[0]) < 0)
                        goto L186b78;
                    r[3].ud[0] = sx((r[19].uw[0] << 5) + r[19].uw[0]);
                    r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 5) + r[18].uw[0]);
                    DC_FIELD(CNPCharacter, partsNo, call.ram, r[2].uw[0]) = r[4].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[20].uw[0]));
                    if (call.callGuest(8, 0x1a1880, 0x186ae4)) // CEditGround::GetPartsObject
                        return;
                L186ae4:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d19bf0;
                        r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[20].uw[0]));
                        if (call.callGuest(8, 0x199fd0, 0x186b00)) // CEditPartsInfo::GetPartsInfo
                            return;
                    L186b00:
                        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, inUse, call.ram, r[2].uw[0]));
                        if (sd(r[3].ud[0]) > 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(VillagerInfo, partsEntry, call.ram, r[20].uw[0]) << 5);
                            r[2].ud[0] = sx(word(call, (r[3].uw[0] + r[2].uw[0]) + 0x2c));
                            if (r[2].ud[0] != 0)
                            {
                                r[21].ud[0] = 1;
                            }
                        }
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d19bf0;
                        r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[20].uw[0]));
                        if (call.callGuest(8, 0x19a020, 0x186b3c)) // CEditPartsInfo::CheckComplete
                            return;
                    L186b3c:
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x1d20000;
                            r[4].ud[0] = 0x1d19bf0;
                            r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[20].uw[0]));
                            if (call.callGuest(8, 0x19a100, 0x186b58)) // CEditPartsInfo::GetCompEvent
                                return;
                        L186b58:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(DC_FIELD(VillagerInfo, waitCompEvent, call.ram, r[20].uw[0]));
                                if (r[2].ud[0] != 0)
                                {
                                    r[21] = {};
                                    goto L186b98;
                                L186b78:
                                    r[3].ud[0] = sx((r[19].uw[0] << 5) + r[19].uw[0]);
                                    r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 5) + r[18].uw[0]);
                                    DC_FIELD(CNPCharacter, partsNo, call.ram, r[2].uw[0]) = r[4].uw[0];
                                    r[21].ud[0] = 1;
                                }
                            }
                        }
                    }
                L186b98:
                    r[2].ud[0] = sx(DC_FIELD(VillagerInfo, walks, call.ram, r[20].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = r[16];
                        r[5].ud[0] = sx(DC_FIELD(VillagerInfo, number, call.ram, r[20].uw[0]));
                        r[6].ud[0] = sx(call.sp() + 0x200);
                        if (call.callGuest(8, 0x1a2d10, 0x186bb8)) // CEditGround::GetPeoplePos
                            return;
                    L186bb8:
                        if (r[2].ud[0] != 0)
                        {
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1f8) = 0;
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1f0) = 0;
                            r[3].ud[0] = sx(call.sp() + 0x20c);
                            f[0] = DC_MEMBER(FVector, w, call.ram, r[3].uw[0]);
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1f4) = f[0];
                            r[2].ud[0] = 0x3f800000;
                            DC_MEMBER(FVector, w, call.ram, r[3].uw[0]) = r[2].uw[0];
                            r[4].ud[0] = sx(call.sp() + 0x1e0);
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            if (call.callGuest(8, 0x121830, 0x186bec)) // sceVu0CopyVector
                                return;
                        L186bec:
                            r[4].ud[0] = sx(r[20].uw[0] + 0x70);
                            r[5].ud[0] = sx(call.sp() + 0x1e0);
                            if (call.callGuest(8, 0x121830, 0x186bfc)) // sceVu0CopyVector
                                return;
                        L186bfc:
                            r[4].ud[0] = sx(r[20].uw[0] + 0x80);
                            r[5].ud[0] = sx(call.sp() + 0x1f0);
                            if (call.callGuest(8, 0x121830, 0x186c0c)) // sceVu0CopyVector
                                return;
                        L186c0c:
                            goto L186c18;
                        }
                        r[21] = {};
                    }
                L186c18:
                    r[3].ud[0] = sx((r[19].uw[0] << 5) + r[19].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] + (r[3].uw[0] << 2));
                    r[23].ud[0] = sx(r[2].uw[0] << 5);
                    r[22].ud[0] = sx(r[18].uw[0] + r[23].uw[0]);
                    r[4] = r[22];
                    if (call.callGuest(8, 0x156350, 0x186c3c)) // CNPCharacter::ClearSeq
                        return;
                L186c3c:
                    r[3] = r[22];
                    DC_FIELD(CNPCharacter, talkVariants, call.ram, r[3].uw[0]) = DC_FIELD(VillagerInfo, walks, call.ram, r[20].uw[0]);
                    r[2].ud[0] = sx(DC_FIELD(VillagerInfo, number, call.ram, r[20].uw[0]));
                    DC_FIELD(CNPCharacter, talkInfo, call.ram, r[3].uw[0]) = r[2].uw[0];
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x1e0);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[22].uw[0]) + 0x14));
                    if (call.callGuest(8, r[25].uw[0], 0x186c68))
                        return;
                L186c68:
                    r[4] = r[22];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1f0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1f4);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1f8);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[22].uw[0]) + 0x30));
                    if (call.callGuest(8, r[25].uw[0], 0x186c88))
                        return;
                L186c88:
                    r[3] = r[22];
                    DC_FIELD(CNPCharacter, homeReady, call.ram, r[3].uw[0]) = r[21].uw[0];
                    DC_FIELD(CNPCharacter, motionNo, call.ram, r[3].uw[0]) = 0;
                    DC_FIELD(CNPCharacter, motionFlags, call.ram, r[3].uw[0]) = 0;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_FIELD(CNPCharacter, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L186ca4:
                r[2].ud[0] = sd(r[19].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x186a6c))
                    return;
            }
            r[4].ud[0] = sx(DC_MEMBER(EdInitVilagerPositionFrame, seed, call.ram, call.sp() + 0xbc));
            if (call.callGuest(8, 0x1046e8, 0x186cbc)) // srand
                return;
        }
    L186cbc:
        call.close(0x210, saves);
    }
    DC_RESUMES(0x186510, 0x186568, 0x1865a4, 0x1865e0, 0x1865f0, 0x186600, 0x186630, 0x186658, 0x186678, 0x186574,
               0x1866a4, 0x1866d0, 0x1866e4, 0x1866f4, 0x186720, 0x186750, 0x1867b8, 0x1867ac, 0x1867fc, 0x186860,
               0x1868ac, 0x18686c, 0x1868c8, 0x186908, 0x186920, 0x186944, 0x186960, 0x1869ac, 0x1869c8, 0x186928,
               0x1867f0, 0x186a28, 0x186a58, 0x186a30, 0x186a98, 0x186aa8, 0x186ae4, 0x186b00, 0x186b3c, 0x186b58,
               0x186bb8, 0x186bec, 0x186bfc, 0x186c0c, 0x186c3c, 0x186c68, 0x186c88, 0x186a6c, 0x186cbc);

    // void SetPacketReadBuffer(int, int): the read buffer and the packet buffers set up.
    DC_ROUTINE(0x125ae0, "SetPacketReadBuffer__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x125b04: goto L125b04;
        case 0x125b1c: goto L125b1c;
        case 0x125b34: goto L125b34;
        case 0x125b44: goto L125b44;
        case 0x125b58: goto L125b58;
        case 0x125ba0: goto L125ba0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        if (call.callGuest(8, 0x127a00, 0x125b04)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125b04:
        w.readBuffer = r[2].uw[0];
        r[2].ud[0] = sx(0);
        goto L125b58;
        r[5] = r[17];
        if (call.callGuest(8, 0x127a00, 0x125b1c)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125b1c:
        r[16] = r[2];
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[5] = r[17];
        if (call.callGuest(8, 0x127a00, 0x125b34)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125b34:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x12c720, 0x125b44)) // MGInitVif1Packet
            return;
    L125b44:
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        r[5].ud[0] = 0x800;
        if (call.callGuest(8, 0x127a00, 0x125b58)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125b58:
        r[1].ud[0] = 0x1c70000;
        packetWorkBuffer(call.ram).base = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        packetWorkBuffer(call.ram).size = 0x800u;
        r[2].ud[0] = 0x1c70000;
        world().workBuffer = 0x1c74990;
        DC_FIELD(CDataAlloc2, used, call.ram, world().workBuffer) = 0;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298d88;
        r[1].ud[0] = 0x1c70000;
        r[5].ud[0] = sx(dataAllocCount(call.ram).count);
        r[2].ud[0] = 0x190000;
        r[6].ud[0] = r[2].ud[0] | 0xc990;
        if (call.callGuest(8, 0x104698, 0x125ba0)) // printf
            return;
    L125ba0:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x125ae0, 0x125b04, 0x125b1c, 0x125b34, 0x125b44, 0x125b58, 0x125ba0);

    // void EdInitVilager(VILLAGER_INFO *, CEditGround *, ...): the town's villagers loaded and placed.
    DC_ROUTINE(0x185f40, "EdInitVilager__FP13VILLAGER_INFOP11CEditGroundP1", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185fd8: goto L185fd8;
        case 0x186000: goto L186000;
        case 0x18600c: goto L18600c;
        case 0x186028: goto L186028;
        case 0x186044: goto L186044;
        case 0x186080: goto L186080;
        case 0x185f88: goto L185f88;
        default: break;
        }
        call.open(0x140, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[19].ud[0] = sx(w.readBuffer);
        if (r[16].ud[0] != 0)
        {
            r[19] = r[16];
        }
        r[18] = {};
        goto L186084;
        for (;;)
        {
        L185f88:
            r[3].ud[0] = sx(r[17].uw[0] + (((r[18].uw[0] << 3) + r[18].uw[0]) << 4));
            r[21].ud[0] = sx(((r[18].uw[0] << 2) + call.sp()) + 0x80);
            word(call, r[21].uw[0]) = r[3].uw[0];
            DC_FIELD(VillagerInfo, placed, call.ram, r[3].uw[0]) = 0;
            r[3].ud[0] = sx((r[18].uw[0] << 5) + r[18].uw[0]);
            r[20].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[22].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[4] = r[22];
            if (call.callGuest(8, 0x1569e0, 0x185fd8)) // CNPCharacter::Initialize
                return;
        L185fd8:
            r[3].ud[0] = sx(r[18].uw[0] + 0x36);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(0x1d2701cu + r[20].uw[0]);
            DC_MEMBER(CNPCharacter, textureGroup, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[20].ud[0] = sx(word(call, r[21].uw[0]));
            r[4].ud[0] = sx(r[22].uw[0] + 0x1448);
            r[5] = r[20];
            if (call.callGuest(8, 0x105568, 0x186000)) // strcpy
                return;
        L186000:
            r[4].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x1777d0, 0x18600c)) // GetEditDataDir
                return;
        L18600c:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b0a8;
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[20];
            if (call.callGuest(8, 0x105058, 0x186028)) // sprintf
                return;
        L186028:
            if (r[16].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5] = r[19];
                r[6].ud[0] = sx(call.sp() + 0x13c);
                if (call.callGuest(8, 0x13eab0, 0x186044)) // LoadFileBG
                    return;
            L186044:
                r[3].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x13c)) >> 6) + 0x1) << 6);
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4) << 4);
                r[19].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
            }
            else
            {
                r[4] = r[20];
                r[5] = r[22];
                r[2].ud[0] = 0x1d20000;
                r[6].ud[0] = 0x1d1b360;
                if (call.callGuest(8, 0x186290, 0x186080)) // EdLoadVillager
                    return;
            }
        L186080:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L186084:
            r[3].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x185f88))
                return;
        }
        call.close(0x140, saves);
    }
    DC_RESUMES(0x185f40, 0x185fd8, 0x186000, 0x18600c, 0x186028, 0x186044, 0x186080, 0x185f88);

    // EdVillagerAppearMove(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x185720, "EdVillagerAppearMove__Fiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L185734;
        r[3].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L185734:
        }
        else
        {
            r[4].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 2);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3cb64u + r[4].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(VillagerAppear, priority, call.ram, r[3].uw[0]));
            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3cb68u + r[4].uw[0]);
                DC_MEMBER(VillagerAppear, moveTo, call.ram, r[3].uw[0]) = r[5].uw[0];
            }
        }
        return;
    }

    // RestoreVillagerInfo(VILLAGER_INFO *): a leaf (no calls).
    DC_ROUTINE(0x185780, "RestoreVillagerInfo__FP13VILLAGER_INFO", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1857ac: goto L1857ac;
        case 0x18578c: goto L18578c;
        default: break;
        }
        r[8] = {};
        goto L1857cc;
        for (;;)
        {
        L18578c:
            r[5].ud[0] = sx(((r[8].uw[0] << 3) + r[8].uw[0]) << 4);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = 0x1d3cc20;
            r[7].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[6].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[5].ud[0] = 9;
            for (;;)
            {
            L1857ac:
                lq(call.ram, r[7].uw[0], &r[3]);
                r[7].ud[0] = sx(r[7].uw[0] + 0x10);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                sq(call.ram, r[6].uw[0], &r[3]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1857ac))
                    return;
            }
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        L1857cc:
            r[3].ud[0] = sd(r[8].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18578c))
                return;
        }
        return;
    }
    DC_RESUMES(0x185780, 0x1857ac, 0x18578c);

    // EdSelectVillager(VILLAGER_INFO *, float, EDIT_MAP_INFO *): it calls EdInitVillagerTable, EdGetTime.
    DC_ROUTINE(0x1857e0, "EdSelectVillager__FP13VILLAGER_INFOfP13EDIT_MAP_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x18580c: goto L18580c;
        case 0x185818: goto L185818;
        case 0x185824: goto L185824;
        case 0x18585c: goto L18585c;
        case 0x185930: goto L185930;
        case 0x1858d0: goto L1858d0;
        case 0x185a1c: goto L185a1c;
        case 0x185a84: goto L185a84;
        case 0x1859b0: goto L1859b0;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        f[20] = f[12];
        r[16] = r[5];
        r[4] = r[16];
        if (call.callGuest(8, 0x1854c0, 0x18580c)) // EdInitVillagerTable
            return;
    L18580c:
        f[12] = f[20];
        if (call.callGuest(8, 0x187e60, 0x185818)) // EdGetTime
            return;
    L185818:
        r[2] = {};
        goto L185840;
        for (;;)
        {
        L185824:
            r[5].ud[0] = sx(0xffffffff);
            r[4].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3cb30u + r[4].uw[0]);
            DC_ELEMENT(VillagerControl, chosen, call.ram, r[3].uw[0]) = r[5].uw[0];
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L185840:
            r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x185824))
                return;
        }
        r[3] = {};
        r[2] = {};
        goto L1858ac;
    L18585c:
        r[4].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3cb60u + (((r[2].uw[0] << 1) + r[2].uw[0]) << 2));
        r[5].ud[0] = sx(DC_MEMBER(VillagerAppear, state, call.ram, r[4].uw[0]));
        r[4].ud[0] = 4;
        if (r[5].ud[0] != r[4].ud[0])
        {
            r[4].ud[0] = 2;
            if (r[5].ud[0] != r[4].ud[0])
                goto L1858a8;
        }
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3cb30u + r[5].uw[0]);
        DC_ELEMENT(VillagerControl, chosen, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1858a8:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1858ac:
        r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[4].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x18585c))
                    return;
                goto L18585c;
            }
        }
        r[2] = {};
        goto L18598c;
    L1858d0:
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[4].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3cb00u + r[5].uw[0]);
        r[8].ud[0] = sx(DC_ELEMENT(VillagerControl, table, call.ram, r[4].uw[0]));
        if (sd(r[8].ud[0]) >= 0)
        {
            r[4].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(0x1d3cb60u + (((r[8].uw[0] << 1) + r[8].uw[0]) << 2));
            r[5].ud[0] = sx(DC_MEMBER(VillagerAppear, state, call.ram, r[4].uw[0]));
            r[4].ud[0] = 3;
            if (r[5].ud[0] != r[4].ud[0])
            {
                r[4].ud[0] = 1;
                if (r[5].ud[0] != r[4].ud[0])
                {
                    r[7] = {};
                    r[6] = {};
                    goto L18595c;
                L185930:
                    r[5].ud[0] = sx(r[6].uw[0] << 2);
                    r[4].ud[0] = 0x1d40000;
                    r[4].ud[0] = sx(0x1d3cb30u + r[5].uw[0]);
                    r[4].ud[0] = sx(DC_ELEMENT(VillagerControl, chosen, call.ram, r[4].uw[0]));
                    if (r[4].ud[0] == r[8].ud[0])
                    {
                        r[7].ud[0] = 1;
                    }
                    else
                    {
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L18595c:
                        r[4].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[4].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x185930))
                                return;
                            goto L185930;
                        }
                    }
                    if (r[7].ud[0] == 0)
                    {
                        r[5].ud[0] = sx(r[3].uw[0] << 2);
                        r[4].ud[0] = 0x1d40000;
                        r[4].ud[0] = sx(0x1d3cb30u + r[5].uw[0]);
                        DC_ELEMENT(VillagerControl, chosen, call.ram, r[4].uw[0]) = r[8].uw[0];
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    }
                }
            }
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L18598c:
            r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                if (r[4].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1858d0))
                        return;
                    goto L1858d0;
                }
            }
        }
        r[2] = {};
        goto L185aa4;
        for (;;)
        {
        L1859b0:
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = 0x1d3cb30;
            r[8].ud[0] = sx(r[3].uw[0] + (r[2].uw[0] << 2));
            r[4].ud[0] = sx(DC_ELEMENT(VillagerControl, chosen, call.ram, r[8].uw[0]));
            if (sd(r[4].ud[0]) < 0)
            {
                r[3].ud[0] = sx(r[17].uw[0] + (((r[2].uw[0] << 3) + r[2].uw[0]) << 4));
                DC_ELEMENT(VillagerInfo, name, call.ram, r[3].uw[0]) = static_cast<uint8_t>(0); // villager i's name cleared when chosen[i] is empty (-1)
            }
            else
            {
                r[4].ud[0] = sx((((r[4].uw[0] << 3) + r[4].uw[0]) << 4) + r[16].uw[0]);
                r[9].ud[0] = sx(((r[2].uw[0] << 3) + r[2].uw[0]) << 4);
                r[3].ud[0] = sx(r[17].uw[0] + r[9].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x8400;
                r[7].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[5].ud[0] = 9;
                r[6] = r[3];
                for (;;)
                {
                L185a1c:
                    lq(call.ram, r[7].uw[0], &r[4]);
                    r[7].ud[0] = sx(r[7].uw[0] + 0x10);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    sq(call.ram, r[6].uw[0], &r[4]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x185a1c))
                        return;
                }
                r[5].ud[0] = sx(DC_ELEMENT(VillagerControl, chosen, call.ram, r[8].uw[0]));
                r[4].ud[0] = 0x1d40000;
                r[5].ud[0] = sx(0x1d3cb60u + (((r[5].uw[0] << 1) + r[5].uw[0]) << 2));
                r[4].ud[0] = sx(DC_MEMBER(VillagerAppear, state, call.ram, r[5].uw[0]));
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(DC_MEMBER(VillagerAppear, moveTo, call.ram, r[5].uw[0] + 0x8));
                    if (sd(r[5].ud[0]) >= 0)
                    {
                        r[4].ud[0] = sx(r[9].uw[0] + r[17].uw[0]);
                        DC_FIELD(VillagerInfo, walks, call.ram, r[4].uw[0]) = r[5].uw[0];
                    }
                }
                r[4].ud[0] = 0x1d40000;
                r[4].ud[0] = 0x1d3cc20;
                r[6].ud[0] = sx(r[4].uw[0] + r[9].uw[0]);
                r[5].ud[0] = 9;
                for (;;)
                {
                L185a84:
                    lq(call.ram, r[3].uw[0], &r[4]);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x10);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    sq(call.ram, r[6].uw[0], &r[4]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x185a84))
                        return;
                }
            }
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L185aa4:
            r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1859b0))
                return;
        }
        r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[17].uw[0] + (((r[2].uw[0] << 3) + r[2].uw[0]) << 4));
            DC_ELEMENT(VillagerInfo, name, call.ram, r[3].uw[0]) = static_cast<uint8_t>(0); // villager i's name cleared when chosen[i] is empty (-1)
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1857e0, 0x18580c, 0x185818, 0x185824, 0x18585c, 0x185930, 0x1858d0, 0x185a1c, 0x185a84, 0x1859b0);

    // EdCheckVillagerIn(int, VILLAGER_INFO *): it calls CEditPartsInfo::GetPartsInfo.
    DC_ROUTINE(0x185af0, "EdCheckVillagerIn__FiP13VILLAGER_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185b88: goto L185b88;
        case 0x185be8: goto L185be8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L185b20;
        }
        r[2] = {};
        goto L185c34;
    L185b20:
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3cb60u + (((r[4].uw[0] << 1) + r[4].uw[0]) << 2));
        r[3].ud[0] = sx(DC_MEMBER(VillagerAppear, state, call.ram, r[2].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L185c30;
                    }
                }
                r[2] = {};
                goto L185c34;
            }
            r[5] = {};
            goto L185bb4;
            for (;;)
            {
            L185b88:
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(0x1d3cb30u + r[3].uw[0]);
                r[2].ud[0] = sx(DC_ELEMENT(VillagerControl, chosen, call.ram, r[2].uw[0]));
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[2] = {};
                    goto L185c34;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L185bb4:
                r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x185b88))
                    return;
            }
        }
        r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[16].uw[0]));
        if (sd(r[5].ud[0]) < 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19bf0;
            if (call.callGuest(8, 0x199fd0, 0x185be8)) // CEditPartsInfo::GetPartsInfo
                return;
        L185be8:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L185c34;
            }
            r[3].ud[0] = sx(DC_FIELD(VillagerInfo, partsEntry, call.ram, r[16].uw[0]));
            if (sd(r[3].ud[0]) < 0)
            {
                r[2] = {};
                goto L185c34;
            }
            r[3].ud[0] = sx(DC_MEMBER(EditPartPiece, got, call.ram, ((r[3].uw[0] << 5) + r[2].uw[0]) + 0x2c));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == 0) r[2].ud[0] = 0;
            goto L185c34;
        L185c30:
            r[2] = {};
        }
    L185c34:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x185af0, 0x185b88, 0x185be8);

    // EdCheckVillager(int, VILLAGER_INFO *, CEditGround *): it calls CEditPartsInfo::GetPartsInfo,
    // CEditGround::GetPartsObject.
    DC_ROUTINE(0x185c50, "EdCheckVillager__FiP13VILLAGER_INFOP11CEditGround", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x185cc8: goto L185cc8;
        case 0x185cf0: goto L185cf0;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L185c8c;
        }
        r[2] = {};
        goto L185d30;
    L185c8c:
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[18].uw[0]));
            if (sd(r[5].ud[0]) < 0)
            {
                r[2].ud[0] = 1;
                goto L185d30;
            }
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19bf0;
            if (call.callGuest(8, 0x199fd0, 0x185cc8)) // CEditPartsInfo::GetPartsInfo
                return;
        L185cc8:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L185d30;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[18].uw[0]));
            if (call.callGuest(8, 0x1a1880, 0x185cf0)) // CEditGround::GetPartsObject
                return;
        L185cf0:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L185d30;
            }
            r[2].ud[0] = sx(DC_FIELD(VillagerInfo, partsEntry, call.ram, r[18].uw[0]));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L185d30;
            }
            r[3].ud[0] = sx(DC_MEMBER(EditPartPiece, got, call.ram, ((r[2].uw[0] << 5) + r[16].uw[0]) + 0x2c));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == 0) r[2].ud[0] = 0;
        }
    L185d30:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x185c50, 0x185cc8, 0x185cf0);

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
    DC_ROUTINE(0x186360, "EdInitVillagerOnOff__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1863fc: goto L1863fc;
        case 0x186418: goto L186418;
        case 0x186454: goto L186454;
        case 0x186470: goto L186470;
        case 0x186398: goto L186398;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[16] = {};
        goto L1864d0;
        for (;;)
        {
        L186398:
            r[17].ud[0] = sx(r[20].uw[0] + (((r[16].uw[0] << 3) + r[16].uw[0]) << 4));
            r[3].ud[0] = sx(DC_FIELD(VillagerInfo, placed, call.ram, r[17].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[18] = {};
                r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[17].uw[0]));
                if (sd(r[5].ud[0]) < 0)
                    goto L186490;
                r[4].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                r[4].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 5) + r[21].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CNPCharacter, talkInfo, call.ram, r[4].uw[0]));
                if (sd(r[3].ud[0]) < 0)
                    goto L186490;
                DC_FIELD(CNPCharacter, partsNo, call.ram, r[4].uw[0]) = r[5].uw[0];
                r[4] = r[19];
                r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[17].uw[0]));
                if (call.callGuest(8, 0x1a1880, 0x1863fc)) // CEditGround::GetPartsObject
                    return;
            L1863fc:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = 0x1d19bf0;
                    r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[17].uw[0]));
                    if (call.callGuest(8, 0x199fd0, 0x186418)) // CEditPartsInfo::GetPartsInfo
                        return;
                L186418:
                    r[3].ud[0] = sx(DC_FIELD(EditPartRecord, inUse, call.ram, r[2].uw[0]));
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(VillagerInfo, partsEntry, call.ram, r[17].uw[0]) << 5);
                        r[2].ud[0] = sx(word(call, (r[3].uw[0] + r[2].uw[0]) + 0x2c));
                        if (r[2].ud[0] != 0)
                        {
                            r[18].ud[0] = 1;
                        }
                    }
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = 0x1d19bf0;
                    r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[17].uw[0]));
                    if (call.callGuest(8, 0x19a020, 0x186454)) // CEditPartsInfo::CheckComplete
                        return;
                L186454:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d19bf0;
                        r[5].ud[0] = sx(DC_FIELD(VillagerInfo, partsNo, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x19a100, 0x186470)) // CEditPartsInfo::GetCompEvent
                            return;
                    L186470:
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(VillagerInfo, waitCompEvent, call.ram, r[17].uw[0]));
                            if (r[3].ud[0] != 0)
                            {
                                r[18] = {};
                                goto L1864b0;
                            L186490:
                                r[4].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                                r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 5) + r[21].uw[0]);
                                DC_FIELD(CNPCharacter, partsNo, call.ram, r[3].uw[0]) = r[5].uw[0];
                                r[18].ud[0] = 1;
                            }
                        }
                    }
                }
            L1864b0:
                r[4].ud[0] = sx((r[16].uw[0] << 5) + r[16].uw[0]);
                r[3].ud[0] = sx(((r[4].uw[0] + (r[4].uw[0] << 2)) << 5) + r[21].uw[0]);
                DC_FIELD(CNPCharacter, homeReady, call.ram, r[3].uw[0]) = r[18].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1864d0:
            r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x186398))
                return;
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x186360, 0x1863fc, 0x186418, 0x186454, 0x186470, 0x186398);

    // CCollisionMDT::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x125970, "Initialize__13CCollisionMDTFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCollisionMDT, mdtData, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCollisionMDT, polyList, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CCollisionMDT, polyCount, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // htoi(char *): a leaf (no calls).
    DC_ROUTINE(0x125e20, "htoi__FPc", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x125e34: goto L125e34;
        case 0x125e5c: goto L125e5c;
        default: break;
        }
        r[5] = r[4];
        r[6] = {};
        r[2] = {};
        goto L125e38;
        for (;;)
        {
        L125e34:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L125e38:
            r[3] = r[5];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x125e34))
                return;
        }
        r[7].ud[0] = 1;
        r[5] = {};
        goto L125ed0;
        for (;;)
        {
        L125e5c:
            r[3].ud[0] = sx((r[6].uw[0] - r[5].uw[0]) + r[4].uw[0]);
            r[8].ud[0] = byte(call, r[3].uw[0] - 0x1);
            r[9] = {};
            r[3].ud[0] = sd(r[8].ud[0]) < 48 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[8].ud[0]) < 58 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[9].ud[0] = sx(r[8].uw[0] - 0x30);
                }
            }
            r[3].ud[0] = sd(r[8].ud[0]) < 97 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[8].ud[0]) < 103 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[9].ud[0] = sx(r[8].uw[0] - 0x57);
                }
            }
            r[3].ud[0] = sd(r[8].ud[0]) < 65 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[8].ud[0]) < 71 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[9].ud[0] = sx(r[8].uw[0] - 0x37);
                }
            }
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[9].uw[0], r[7].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 4);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L125ed0:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x125e5c))
                return;
        }
        return;
    }
    DC_RESUMES(0x125e20, 0x125e34, 0x125e5c);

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
    DC_ROUTINE(0x125a90, "SetDataBuffer__FP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x125ab8: goto L125ab8;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2ab080;
        if (call.callGuest(8, 0x127a00, 0x125ab8)) // CDataAlloc_1_1690000_::Alloc64
            return;
    L125ab8:
        DC_FIELD(CDataAlloc2, base, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(CDataAlloc2, size, call.ram, r[17].uw[0]) = r[16].uw[0];
        DC_FIELD(CDataAlloc2, used, call.ram, r[17].uw[0]) = 0;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x125a90, 0x125ab8);
}
