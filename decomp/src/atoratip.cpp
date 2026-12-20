// The town editor's Atla plates (DrawAtora: the plate, its icon, its tips' chips and marks, an event plate's swaying
// picture) and the tips' relation marks (AtoraTipRelationDraw, the town editor's part info): a part's relation count
// draws a small mark (shifted by the count's last digit, blinking on a 460-frame cycle) and, from ten, a large one. The
// cycle's frame count and its first-call byte left guest RAM for the native world (world.h: atoraTip...), and
// DrawAtora's frame count (world.h: atoraFrame).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void AtoraTipRelationDraw(int x, int y, EDITPARTS_INFO *info, int, int count, int alpha): nothing without the
    // info. A count from 20 to 48 draws nothing (the cycle stays). Else the small mark (from 0xAC, 0x186, 12 x 14;
    // from 0xB8 at (x - 10, y + 8) for a count whose last digit is 1, at (x + 12, y - 12) for 2), 3 lower from 0x194
    // and 10 high past frame 200 of the 460-frame cycle, for a count of 1 to 49; from ten the large one (from 0xDC,
    // 0x15A, 36 x 37, 35 high) at (x, y); both from gp - 0x694C's texture. The cycle counts on, back to 0 at a
    // million.
    DC_ROUTINE(0x218960, "AtoraTipRelationDraw__FiiP14EDITPARTS_INFOiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x218aac: goto smallDrawn;
        case 0x218b04: goto largeDrawn;
        default: break;
        }
        call.open(0x90, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[8];
        r[16] = r[9];
        if (r[6].ud[0] == 0)
            goto out;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.atoraTipStarted)));
        if (r[3].ud[0] == 0)
        {
            w.atoraTipFrame = 0;
            r[3].ud[0] = 1;
            w.atoraTipStarted = 1;
        }
        r[7].ud[0] = 0xac;
        r[8].ud[0] = 0x186;
        r[9].ud[0] = 0xe;
        if (sd(r[17].ud[0]) > 0)
        {
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = 0xc;
                r[6].ud[0] = sx(0xfffffff4);
            }
            else
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[5].ud[0] = sx(0xfffffff6);
                    r[6].ud[0] = 8;
                    r[7].ud[0] = sx(r[7].uw[0] + 0xc);
                }
            }
        }
        r[4].ud[0] = sx(w.atoraTipFrame);
        r[3].ud[0] = 0x1cc;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[1].ud[0] = sd(r[3].ud[0]) < 201 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 3);
            r[8].ud[0] = sx(r[8].uw[0] + 0xe);
            r[9].ud[0] = 0xa;
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 49 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto out;
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 50 ? 1 : 0;
        if (!(r[1].ud[0] == 0 || sd(r[17].ud[0]) <= 0))
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[7].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[8].uw[0];
            r[3].ud[0] = 0xc;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = 0xc;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[9].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[19].uw[0] + r[5].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] + r[6].uw[0]);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = 0xc;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[9].uw[0];
            r[4].ud[0] = sx(w.atoraPlateTexture);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x218aac)) // DrawMenu2DSprite
                return;
        }
    smallDrawn:
        r[3].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0xdc;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0xdc;
            r[2].ud[0] = 0x15a;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0x15a;
            r[3].ud[0] = 0x24;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = 0x24;
            r[2].ud[0] = 0x25;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = 0x25;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[18].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 0x24;
            r[2].ud[0] = 0x23;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = 0x23;
            r[4].ud[0] = sx(w.atoraPlateTexture);
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[6].ud[0] = sx(call.sp() + 0x80);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x218b04)) // DrawMenu2DSprite
                return;
        }
    largeDrawn:
        w.atoraTipFrame = w.atoraTipFrame + 1;
        r[3].ud[0] = sx(w.atoraTipFrame);
        if (sd(r[3].ud[0]) >= 0)
        {
            r[1].ud[0] = 0xf4240;
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto out;
        }
        w.atoraTipFrame = 0;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x218960, 0x218aac, 0x218b04);

    // void DrawAtora(int x, int y, int part, int alpha): the town editor's Atla plate for a part, at (x, y) while y is
    // -100..460. Its info (CEditPartsInfo, edPartsInfo), its Atla data, whether it is complete and all its tips got,
    // and its kind (AtoraCompOrEvent). The plate (256 x 121 from gp - 0x694C's texture, the lower half when all are got
    // or it is placed, not yet set); its placement bar while placed (not in town 5); its icon (the data's + 8: 6 to a
    // row of 84 x 84 cells from 0x104, at (x + 32, y + 8), or (x + 20, y + 12) when complete in town 5 - none when
    // not). With no chips a "none" label (two sprites at x + 136); for a plate of tips up to six chips in two rows of
    // three (44 apart): the chip's status (50 when it cannot show), its relation marks, its hole (AtoraTipGetTexPos,
    // AtoraTipHoleTexInfoGet's tint) unless 50 or (placed and) below 3, its object or person, and for a person not yet
    // talked to and not complete a "talk" mark 70 of every (number + 75) frames (world.h: atoraTalkFrame); for an event
    // plate its picture sways by cosines of the frame (world.h: atoraFrame) over 160, 180 and 140 plus half the found
    // count. The frame counts on, back to 0 at 320000.
    DC_ROUTINE(0x219460, "DrawAtora__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                     {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                     {17, 0x20}, {16, 0x10}};
        constexpr int16_t kPi = -0x7f50;
        constexpr uint32_t kTown = 0x1da80dc, kSprite = 0x22cf20, kToInt = 0x1110b0, kCos = 0x11d6b0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto town = [&] {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, kTown}));
        };
        // A sprite: the source (at + 0x10: u, v, w, h) to the target (at: x, y, w, h) from the texture (gp + tex).
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t w0, uint32_t h0) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = w0;
            local(at + 0xc) = h0;
        };
        const auto sprite = [&](uint32_t texture, uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(texture);
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = sx(call.sp() + at + 0x10);
            r[7] = r[19];
            return call.callGuest(8, kSprite, ret); // DrawMenu2DSprite
        };
        // f2 = 2 pi x the frame (world.h: atoraFrame).
        const auto angle = [&] {
            f[1] = bozo::ps2f::fromInt(static_cast<uint32_t>(w.atoraFrame));
            f[0] = gpWord(call, kPi);
            f[2] = bozo::fmul(call.ctx, f[0], f[1]);
        };
        switch (call.from)
        {
        case 0x2194d4: goto info;
        case 0x2194f4: goto atra;
        case 0x219508: goto complete;
        case 0x219518: goto allGot;
        case 0x219528: goto kind;
        case 0x2195a8: goto plated;
        case 0x2195e4: goto bar;
        case 0x2196dc: goto icon;
        case 0x21974c: goto none1;
        case 0x219798: goto counted;
        case 0x2197b4: goto chip;
        case 0x2197dc: goto chipData;
        case 0x219804: goto status;
        case 0x219814: goto display;
        case 0x219850: goto relation;
        case 0x219890: goto texPos;
        case 0x2198a0: goto holeInfo;
        case 0x2198f4: goto hole;
        case 0x219924: goto person;
        case 0x219950: goto talked;
        case 0x2199d4: goto chipNext;
        case 0x219a20: goto found;
        case 0x219a90: goto cos1;
        case 0x219ac0: goto int1;
        case 0x219aec: goto int2;
        case 0x219b0c: goto int3;
        case 0x219b34: goto int4;
        case 0x219b68: goto cos2;
        case 0x219b90: goto int5;
        case 0x219bc8: goto sin1;
        case 0x219bf0: goto int6;
        case 0x219c24: goto int7;
        case 0x219c34: goto int8;
        case 0x219c50: goto counted;
        default: break;
        }
        call.open(0x1d0, saves);
        local(4) = f[21];
        local(0) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[17] = r[6];
        r[19] = r[7];
        r[3].ud[0] = sd(r[20].ud[0]) < -100 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        r[1].ud[0] = sd(r[20].ud[0]) < 461 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(world().edPartsInfo);
        r[5] = r[17];
        if (call.callGuest(8, 0x199fd0, 0x2194d4)) // CEditPartsInfo::GetPartsInfo
            return;
    info:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
            goto out;
        town();
        r[5].ud[0] = sx(DC_FIELD(EditPartRecord, partNo, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x158e00, 0x2194f4)) // GetEditAtraPartsData
            return;
    atra:
        local(0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(world().edPartsInfo);
        r[5] = r[17];
        if (call.callGuest(8, 0x19a020, 0x219508)) // CEditPartsInfo::CheckComplete
            return;
    complete:
        local(0xb8) = r[2].uw[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x218500, 0x219518)) // AtoraAllTipGet
            return;
    allGot:
        local(0xbc) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x218610, 0x219528)) // AtoraCompOrEvent
            return;
    kind:
        r[17] = r[2];
        local(0x1c4) = 0;
        local(0x1c8) = 0;
        r[2].ud[0] = sx(local(0xbc));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(EditPartRecord, inUse, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
                goto plate;
            r[2].ud[0] = sx(DC_FIELD(EditPartRecord, pieces[0].tipId, call.ram, r[16].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
                goto plate;
        }
        r[2].ud[0] = 0x78;
        local(0x1c8) = 0x78;
    plate:
        r[2].ud[0] = sx(local(0x1c8));
        rect(0xf0, 0, r[2].uw[0], 0x100, 0x79);
        r[3].ud[0] = 0x100;
        r[2].ud[0] = 0x79;
        rect(0xe0, r[21].uw[0], r[20].uw[0], 0x100, 0x78);
        r[2].ud[0] = 0x78;
        if (sprite(w.atoraPlateTexture, 0xe0, 0x2195a8))
            return;
    plated:
        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) > 0 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            town();
            r[3].ud[0] = 5;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[4] = r[16];
                r[5] = r[21];
                r[6] = r[20];
                r[7] = r[19];
                if (call.callGuest(8, 0x219210, 0x2195e4)) // AtoraPlateDrawHaichiBar
                    return;
            }
        }
    bar:
        r[3].ud[0] = sx(r[21].uw[0] + 0x20);
        r[4].ud[0] = sx(r[20].uw[0] + 8);
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(local(0xb4));
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 8));
        r[6].ud[0] = 6;
        bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[6].uw[0]);
        r[7].ud[0] = call.ctx->lo;
        r[7].ud[0] = sx((r[7].uw[0] << 3) - r[7].uw[0]);
        local(0x1c4) = (((r[7].uw[0] << 2) - r[7].uw[0]) << 2) + 0x104;
        r[7].ud[0] = sx(r[8].uw[0] + 6);
        r[6].ud[0] = 6;
        bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
        r[7].ud[0] = call.ctx->hi;
        r[7].ud[0] = sx((r[7].uw[0] << 3) - r[7].uw[0]);
        r[6].ud[0] = sx(((r[7].uw[0] << 2) - r[7].uw[0]) << 2);
        local(0x1c8) = r[6].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, kTown}));
        r[6].ud[0] = 5;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[6].ud[0] = sx(local(0xb8));
            if (r[6].ud[0] == 0)
                r[5] = {};
            else
            {
                r[3].ud[0] = sx(r[21].uw[0] + 0x14);
                r[4].ud[0] = sx(r[20].uw[0] + 0xc);
            }
        }
        if (r[5].ud[0] != 0)
        {
            r[5].ud[0] = sx(local(0x1c8));
            r[2].ud[0] = sx(local(0x1c4));
            rect(0x110, r[2].uw[0], r[5].uw[0], 0x54, 0x54);
            r[2].ud[0] = 0x54;
            rect(0x100, r[3].uw[0], r[4].uw[0], 0x54, 0x54);
            if (sprite(w.atoraPlateTexture, 0x100, 0x2196dc))
                return;
        }
    icon:
        local(0x1c4) = 0;
        local(0x1c8) = 0;
        r[22].ud[0] = 0x78;
        r[3].ud[0] = 8;
        local(0xc0) = 8;
        r[3].ud[0] = sx(local(0xb4));
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
        if (sd(r[3].ud[0]) < 0)
        {
            rect(0x130, 0, 0xf0, r[22].uw[0], 0x5c);
            r[2].ud[0] = sx(r[20].uw[0] - 1);
            rect(0x120, r[21].uw[0] + 0x88, r[2].uw[0], r[22].uw[0], 0x5d);
            r[2].ud[0] = 0x5d;
            if (sprite(w.atoraPlateTexture, 0x120, 0x21974c))
                return;
        none1:
            rect(0x150, 0, 0x164, 0x64, 0x1c);
            r[4].ud[0] = 0x64;
            r[3].ud[0] = 0x1c;
            r[2].ud[0] = sx(r[20].uw[0] + 7);
            rect(0x140, r[21].uw[0] + 0x88, r[2].uw[0], 0x64, 0x1c);
            if (sprite(w.atoraPlateTexture, 0x140, 0x219798))
                return;
        }
        else
        {
            if (r[17].ud[0] == 0)
            {
                r[17] = {};
                goto chipTest;
                for (;;)
                {
                chip:
                    town();
                    r[18].ud[0] = sx(((r[17].uw[0] << 3) - r[17].uw[0]) << 2);
                    r[2].ud[0] = sx(local(0xb4));
                    r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
                    if (call.callGuest(8, 0x158e80, 0x2197dc)) // GetEditAtraChipData
                        return;
                chipData:
                    r[3].ud[0] = sx(local(0xb4));
                    r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                    r[18].ud[0] = sx(r[3].uw[0] + 0x14);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
                    if (sd(r[3].ud[0]) >= 0)
                    {
                        r[4] = r[16];
                        r[5] = r[17];
                        if (call.callGuest(8, 0x218810, 0x219804)) // AtoraTipStatusSearch
                            return;
                    status:
                        local(0xd0) = r[2].uw[0];
                        r[4] = r[18];
                        if (call.callGuest(8, 0x2188e0, 0x219814)) // AtraTipCanDisplay
                            return;
                    display:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x32;
                            local(0xd0) = 0x32;
                        }
                        r[30].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
                        r[2].ud[0] = sx(local(0xc0));
                        r[23].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                        r[4] = r[30];
                        r[5] = r[23];
                        r[6] = r[16];
                        r[7] = r[17];
                        r[8].ud[0] = sx(local(0xd0));
                        r[9] = r[19];
                        if (call.callGuest(8, 0x218960, 0x219850)) // AtoraTipRelationDraw
                            return;
                    relation:
                        r[3].ud[0] = sx(word(call, r[18].uw[0] + 4));
                        if (sd(r[3].ud[0]) >= 0)
                        {
                            r[3].ud[0] = sx(local(0xd0));
                            r[1].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                                goto hole;
                        }
                        r[4].ud[0] = 0x32;
                        r[3].ud[0] = sx(local(0xd0));
                        if (r[3].ud[0] != r[4].ud[0])
                        {
                            r[4].ud[0] = sx(DC_FIELD(EditChipAttachment, chipNo, call.ram, r[18].uw[0]));
                            r[5].ud[0] = sx(call.sp() + 0x1c4);
                            r[6].ud[0] = sx(call.sp() + 0x1c8);
                            if (call.callGuest(8, 0x219000, 0x219890)) // AtoraTipGetTexPos
                                return;
                        texPos:
                            r[4].ud[0] = sx(local(0xbc));
                            r[5].ud[0] = sx(call.sp() + 0x1cc);
                            if (call.callGuest(8, 0x2191c0, 0x2198a0)) // AtoraTipHoleTexInfoGet
                                return;
                        holeInfo:
                            r[4].ud[0] = sx(local(0x1c8));
                            r[3].ud[0] = sx(local(0x1c4));
                            rect(0x170, r[3].uw[0], r[4].uw[0], 0x24, 0x25);
                            r[4].ud[0] = 0x24;
                            r[3].ud[0] = 0x25;
                            rect(0x160, r[30].uw[0], r[23].uw[0], 0x24, 0x24);
                            r[4] = r[2];
                            r[5].ud[0] = sx(call.sp() + 0x160);
                            r[6].ud[0] = sx(call.sp() + 0x170);
                            r[7].ud[0] = *Ptr<uint8_t>{call.ram, call.sp() + 0x1cc};
                            r[8].ud[0] = *Ptr<uint8_t>{call.ram, call.sp() + 0x1cd};
                            r[9].ud[0] = *Ptr<uint8_t>{call.ram, call.sp() + 0x1ce};
                            r[10] = r[19];
                            if (call.callGuest(8, 0x22cf90, 0x2198f4)) // DrawMenu2DSprite (tinted)
                                return;
                        }
                    hole:
                        r[6].ud[0] = sx((r[17].uw[0] << 5) + r[16].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(EditPartPiece, got, call.ram, r[6].uw[0] + 0x2c));
                        if (r[3].ud[0] != 0)
                        {
                            r[4] = r[30];
                            r[5] = r[23];
                            r[6].ud[0] = sx(DC_MEMBER(EditPartPiece, tipId, call.ram, r[6].uw[0] + 0x24));
                            r[7].ud[0] = sx(local(0xbc));
                            r[8] = r[19];
                            if (call.callGuest(8, 0x2190e0, 0x219924)) // AtoraTipObjectOrPerson
                                return;
                        person:
                            r[3].ud[0] = sx(local(0xb8));
                            if (r[3].ud[0] == 0)
                            {
                                r[3].ud[0] = sx(DC_FIELD(EditChipAttachment, npcNo, call.ram, r[18].uw[0]));
                                if (sd(r[3].ud[0]) >= 0)
                                {
                                    town();
                                    r[5].ud[0] = sx(DC_FIELD(EditChipAttachment, chipNo, call.ram, r[18].uw[0]));
                                    if (call.callGuest(8, 0x2185a0, 0x219950)) // AlreadyPeopleTalk
                                        return;
                                talked:
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[4].ud[0] = sx(DC_FIELD(EditChipAttachment, chipNo, call.ram, r[18].uw[0]) + 0x4b);
                                        r[3].ud[0] = sx(static_cast<uint32_t>(w.atoraTalkFrame));
                                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[4].uw[0]);
                                        if (r[4].ud[0] == 0)
                                        {
                                            call.ctx->pc = 0x219970;
                                            bozo_break(call.ram, call.ctx, call.rt, 7);
                                        }
                                        r[3].ud[0] = call.ctx->hi;
                                        r[1].ud[0] = sd(r[3].ud[0]) < 70 ? 1 : 0;
                                        if (r[1].ud[0] != 0)
                                        {
                                            rect(0x190, 0xe2, 0, 0x20, 0x16);
                                            r[3].ud[0] = 0x20;
                                            rect(0x180, r[30].uw[0] - 9, r[23].uw[0] - 7, 0x20, 0x15);
                                            r[2].ud[0] = 0x15;
                                            if (sprite(w.atoraCompleteTexture, 0x180, 0x2199d4))
                                                return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                chipNext:
                    r[22].ud[0] = sx(r[22].uw[0] + 0x2c);
                    r[3].ud[0] = 2;
                    if (r[17].ud[0] == r[3].ud[0])
                    {
                        r[22].ud[0] = 0x78;
                        r[3].ud[0] = 0x35;
                        local(0xc0) = 0x35;
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 1);
                chipTest:
                    r[3].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x2197b4))
                        return;
                }
                goto counted;
            }
            r[17].ud[0] = sx(r[21].uw[0] + 0x70);
            r[18].ud[0] = sx(r[20].uw[0] + 6);
            r[20] = {};
            r[3] = {};
            goto foundTest;
        found:
            r[2].ud[0] = sx(DC_MEMBER(EditPartPiece, tipId, call.ram, ((r[3].uw[0] << 5) + r[16].uw[0]) + 0x24));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 0 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    r[20].ud[0] = sx(r[20].uw[0] + 1);
                r[3].ud[0] = sx(r[3].uw[0] + 1);
            foundTest:
                r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x219a20))
                        return;
                    goto found;
                }
            }
            angle();
            f[1] = bozo::ps2f::fromInt(static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 1));
            r[2].ud[0] = 0x43200000;
            f[0] = 0x43200000; // 160.0f
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            f[12] = bozo::fdiv(call.ctx, f[2], f[0]);
            if (call.callGuest(8, kCos, 0x219a90)) // cosf
                return;
        cos1:
            f[21] = f[0];
            f[1] = bozo::ps2f::fromInt(r[17].uw[0] - 6);
            r[2].ud[0] = 0x40c00000;
            f[0] = 0x40c00000; // 6.0f
            f[20] = bozo::fmul(call.ctx, f[0], f[21]);
            f[12] = bozo::fadd(call.ctx, f[1], f[20]);
            if (call.callGuest(8, kToInt, 0x219ac0)) // fptosi
                return;
        int1:
            r[17] = r[2];
            f[1] = bozo::ps2f::fromInt(r[18].uw[0]);
            r[2].ud[0] = 0x40000000;
            f[0] = 0x40000000; // 2.0f
            f[0] = bozo::fmul(call.ctx, f[0], f[21]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kToInt, 0x219aec))
                return;
        int2:
            r[18] = r[2];
            r[2].ud[0] = 0x43000000;
            f[0] = 0x43000000; // 128.0f
            f[20] = bozo::fadd(call.ctx, f[0], f[20]);
            f[12] = f[20];
            if (call.callGuest(8, kToInt, 0x219b0c))
                return;
        int3:
            r[2].ud[0] = 0x42b00000;
            f[1] = 0x42b00000; // 88.0f
            r[2].ud[0] = 0x40400000;
            f[0] = 0x40400000; // 3.0f
            f[0] = bozo::fmul(call.ctx, f[0], f[21]);
            f[21] = bozo::fadd(call.ctx, f[1], f[0]);
            f[12] = f[21];
            if (call.callGuest(8, kToInt, 0x219b34))
                return;
        int4:
            angle();
            r[2].ud[0] = 0x43340000;
            f[1] = 0x43340000; // 180.0f
            f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(r[20].uw[0]));
            f[12] = bozo::fdiv(call.ctx, f[2], f[0]);
            if (call.callGuest(8, kCos, 0x219b68))
                return;
        cos2:
            r[2].ud[0] = 0x41000000;
            f[1] = 0x41000000; // 8.0f
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, kToInt, 0x219b90))
                return;
        int5:
            r[17] = r[2];
            angle();
            r[2].ud[0] = 0x430c0000;
            f[1] = 0x430c0000; // 140.0f
            f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(r[20].uw[0]));
            f[12] = bozo::fdiv(call.ctx, f[2], f[0]);
            if (call.callGuest(8, 0x11d8a0, 0x219bc8)) // sinf
                return;
        sin1:
            r[2].ud[0] = 0x40800000;
            f[1] = 0x40800000; // 4.0f
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            f[0] = bozo::ps2f::fromInt(r[18].uw[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, kToInt, 0x219bf0))
                return;
        int6:
            r[18] = r[2];
            rect(0x1b0, 0, 0x28, 0x80, 0x58);
            r[2].ud[0] = 0x58;
            local(0x1a0) = r[17].uw[0];
            local(0x1a4) = r[18].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, kToInt, 0x219c24))
                return;
        int7:
            local(0x1a8) = r[2].uw[0];
            f[12] = f[21];
            if (call.callGuest(8, kToInt, 0x219c34))
                return;
        int8:
            local(0x1ac) = r[2].uw[0];
            if (sprite(w.atoraCompleteTexture, 0x1a0, 0x219c50))
                return;
        }
    counted:
        w.atoraFrame = static_cast<int32_t>(static_cast<uint32_t>(w.atoraFrame) + 1);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.atoraFrame));
        r[1].ud[0] = 0x4e200;
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0 || sd(r[3].ud[0]) < 0)
            w.atoraFrame = 0;
    out:
        f[21] = local(4);
        f[20] = local(0);
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x219460, 0x2194d4, 0x2194f4, 0x219508, 0x219518, 0x219528, 0x2195a8, 0x2195e4, 0x2196dc, 0x21974c,
               0x219798, 0x2197b4, 0x2197dc, 0x219804, 0x219814, 0x219850, 0x219890, 0x2198a0, 0x2198f4, 0x219924,
               0x219950, 0x2199d4, 0x219a20, 0x219a90, 0x219ac0, 0x219aec, 0x219b0c, 0x219b34, 0x219b68, 0x219b90,
               0x219bc8, 0x219bf0, 0x219c24, 0x219c34, 0x219c50);

    // void AtoraPlateDrawHaichiBar(EDITPARTS_INFO *info, int x, int y, int alpha): a part's placed bar on the Atla
    // plate (atoraPlateTexture, its width by the part's count over its total at + 0x18) and the number built
    // (DrawAtraBuildNum).
    DC_ROUTINE(0x219210, "AtoraPlateDrawHaichiBar__FP14EDITPARTS_INFOiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2192b8: goto L2192b8;
        case 0x2192d0: goto L2192d0;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x53;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[4].uw[0]));
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x219254; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(0x53u - r[3].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0xf4;
        r[2].ud[0] = sx(0x143u - r[4].uw[0]);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[4].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[18].uw[0] + 0xc;
        r[2].ud[0] = sx((r[17].uw[0] + 0x6b) - r[4].uw[0]);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[4].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2192b8)) // DrawMenu2DSprite
            return;
    L2192b8:
        r[4] = r[19];
        r[5] = r[18];
        r[6] = r[17];
        r[7] = r[16];
        if (call.callGuest(8, 0x2192f0, 0x2192d0)) // DrawAtraBuildNum
            return;
    L2192d0:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x219210, 0x2192b8, 0x2192d0);

    // void DrawAtoraNothing(int x, int y, int alpha): the empty plate: nine sprites from atoraPlateTexture.
    DC_ROUTINE(0x219cc0, "DrawAtoraNothing__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x219d24: goto L219d24;
        case 0x219d74: goto L219d74;
        case 0x219dbc: goto L219dbc;
        case 0x219e0c: goto L219e0c;
        case 0x219e60: goto L219e60;
        case 0x219ea8: goto L219ea8;
        case 0x219efc: goto L219efc;
        case 0x219f48: goto L219f48;
        case 0x219f98: goto L219f98;
        default: break;
        }
        call.open(0x160, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = 0xb8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = 0x15a;
        r[2].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = r[18].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = r[17].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = r[2].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x50);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219d24)) // DrawMenu2DSprite
            return;
    L219d24:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0xc8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0x15a;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 4;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[18].uw[0] + 0x12;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[17].uw[0];
        r[2].ud[0] = 0xdc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[3].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219d74)) // DrawMenu2DSprite
            return;
    L219d74:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0xca;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0x15a;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0xee);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[17].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[3].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219dbc)) // DrawMenu2DSprite
            return;
    L219dbc:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0xb8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = 0x168;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[18].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[17].uw[0] + 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[3].uw[0];
        r[2].ud[0] = 0x54;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219e0c)) // DrawMenu2DSprite
            return;
    L219e0c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0xca;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0x168;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = 4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[18].uw[0] + 0xee;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[17].uw[0] + 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
        r[2].ud[0] = 0x54;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219e60)) // DrawMenu2DSprite
            return;
    L219e60:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0xb8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0x16c;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[18].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] + 0x66);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219ea8)) // DrawMenu2DSprite
            return;
    L219ea8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0xc8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0x16c;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = 4;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[18].uw[0] + 0x12;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[17].uw[0] + 0x66;
        r[2].ud[0] = 0xdc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[3].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219efc)) // DrawMenu2DSprite
            return;
    L219efc:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0xca;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0x16c;
        r[3].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[18].uw[0] + 0xee;
        r[2].ud[0] = sx(r[17].uw[0] + 0x66);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[3].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6].ud[0] = sx(call.sp() + 0x130);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219f48)) // DrawMenu2DSprite
            return;
    L219f48:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = 0x7c;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = 0x1a2;
        r[4].ud[0] = 0x84;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[4].uw[0];
        r[3].ud[0] = 0x1e;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[18].uw[0] + 0x40;
        r[2].ud[0] = sx(r[17].uw[0] + 0x2c);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
        r[4].ud[0] = sx(w.atoraPlateTexture);
        r[5].ud[0] = sx(call.sp() + 0x140);
        r[6].ud[0] = sx(call.sp() + 0x150);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x219f98)) // DrawMenu2DSprite
            return;
    L219f98:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x219cc0, 0x219d24, 0x219d74, 0x219dbc, 0x219e0c, 0x219e60, 0x219ea8, 0x219efc, 0x219f48, 0x219f98);

    // int SearchAtoraInfo(int atla): the part of the parts info (edPartsInfo) holding this Atla, or 0.
    DC_ROUTINE(0x218470, "SearchAtoraInfo__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218494: goto L218494;
        case 0x2184bc: goto L2184bc;
        case 0x2184d4: goto L2184d4;
        case 0x2184a0: goto L2184a0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(w.edPartsInfo);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x19a210, 0x218494)) // CEditPartsInfo::GetNextParts
            return;
    L218494:
        r[16].ud[0] = sx(0xffffffff);
        goto L2184d4;
    L2184a0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (r[17].ud[0] == r[16].ud[0])
        {
            r[4].ud[0] = sx(w.edPartsInfo);
            r[5] = r[2];
            if (call.callGuest(8, 0x199fd0, 0x2184bc)) // CEditPartsInfo::GetPartsInfo
                return;
        L2184bc:
        }
        else
        {
            r[4].ud[0] = sx(w.edPartsInfo);
            r[5] = r[2];
            if (call.callGuest(8, 0x19a210, 0x2184d4)) // CEditPartsInfo::GetNextParts
                return;
        L2184d4:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] != r[3].ud[0])
            {
                if (call.checkpoint(32, 0x2184a0))
                    return;
                goto L2184a0;
            }
            r[2] = {};
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x218470, 0x218494, 0x2184bc, 0x2184d4, 0x2184a0);

    // int AtoraAllTipGet(int atla): whether every tip of this Atla is found.
    DC_ROUTINE(0x218500, "AtoraAllTipGet__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x218518: goto L218518;
        case 0x21853c: goto L21853c;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        r[4].ud[0] = sx(w.edPartsInfo);
        if (call.callGuest(8, 0x199fd0, 0x218518)) // CEditPartsInfo::GetPartsInfo
            return;
    L218518:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = 1;
            r[5] = {};
            goto L21857c;
        L21853c:
            r[3].ud[0] = sx(r[2].uw[0] + (r[5].uw[0] << 5));
            r[6].ud[0] = sx(r[3].uw[0] + 0x24);
            if (r[6].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(EditPartPiece, tipId, call.ram, r[6].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(EditPartPiece, got, call.ram, r[6].uw[0] + 0x8));
                    if (r[3].ud[0] == 0)
                    {
                        r[4] = {};
                        goto L218588;
                    }
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L21857c:
                r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x21853c))
                        return;
                    goto L21853c;
                }
            }
        L218588:
            r[2] = r[4];
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x218500, 0x218518, 0x21853c);

    // int AtoraCompOrEvent(EDITPARTS_INFO *): whether the part's Atla is complete or tied to an event.
    DC_ROUTINE(0x218610, "AtoraCompOrEvent__FP14EDITPARTS_INFO", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218648: goto L218648;
        case 0x218684: goto L218684;
        case 0x2186f4: goto L2186f4;
        case 0x2186bc: goto L2186bc;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
        r[5].ud[0] = sx(DC_FIELD(EditPartRecord, partNo, call.ram, r[21].uw[0]));
        if (call.callGuest(8, 0x158e00, 0x218648)) // GetEditAtraPartsData
            return;
    L218648:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L21874c;
            }
            r[4].ud[0] = sx(w.edPartsInfo);
            r[5].ud[0] = sx(DC_FIELD(EditPartRecord, partNo, call.ram, r[21].uw[0]));
            if (call.callGuest(8, 0x19a020, 0x218684)) // CEditPartsInfo::CheckComplete
                return;
        L218684:
            r[16] = r[2];
            r[17] = {};
            r[18].ud[0] = 1;
            r[19] = {};
            if (r[21].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[21].uw[0]));
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[17] = r[18];
                }
                r[20] = {};
                goto L218704;
                for (;;)
                {
                L2186bc:
                    r[2].ud[0] = sx(r[21].uw[0] + (r[20].uw[0] << 5));
                    r[3].ud[0] = sx(r[2].uw[0] + 0x24);
                    r[5].ud[0] = sx(DC_MEMBER(EditPartPiece, tipId, call.ram, r[2].uw[0] + 0x24));
                    r[2].ud[0] = sd(r[5].ud[0]) < 40 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_MEMBER(EditPartPiece, person, call.ram, r[3].uw[0] + 0x1c));
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[1].ud[0] = 0x1db0000;
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                            if (call.callGuest(8, 0x2185a0, 0x2186f4)) // AlreadyPeopleTalk
                                return;
                        L2186f4:
                            if (r[2].ud[0] == 0)
                            {
                                r[18] = {};
                            }
                        }
                    }
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                L218704:
                    r[2].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x2186bc))
                        return;
                }
                r[2].ud[0] = sx(DC_FIELD(EditPartRecord, flags, call.ram, r[21].uw[0])) & 0x1;
                if (r[2].ud[0] != 0)
                {
                    r[19].ud[0] = 1;
                }
            }
            r[2] = {};
            if (r[16].ud[0] != 0)
            {
                if (r[17].ud[0] != 0)
                {
                    if (r[18].ud[0] != 0)
                    {
                        if (r[19].ud[0] == 0)
                        {
                            r[2].ud[0] = 1;
                        }
                    }
                }
            }
        }
    L21874c:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x218610, 0x218648, 0x218684, 0x2186f4, 0x2186bc);

    // DrawAtraBuildNum(EDITPARTS_INFO *, int, int, int): it calls DrawMenuNumber, DrawMenu2DSprite.
    DC_ROUTINE(0x2192f0, "DrawAtraBuildNum__FP14EDITPARTS_INFOiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2193b8: goto L2193b8;
        case 0x219408: goto L219408;
        case 0x219434: goto L219434;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293e60;
        r[3].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16].ud[0] = sx(r[5].uw[0] + 0x8);
        r[4].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] - DC_FIELD(EditPartRecord, placedCount, call.ram, r[19].uw[0]));
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x219348; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->lo;
        if (sd(r[2].ud[0]) > 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x18);
        }
        else
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0xc);
        }
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x219378; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->lo;
        if (sd(r[2].ud[0]) > 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x18);
        }
        else
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0xc);
        }
        r[6].ud[0] = sx(r[18].uw[0] + 0x5);
        r[5] = r[16];
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = sx(call.sp() + 0x50);
        r[9].ud[0] = 1;
        r[10] = r[17];
        if (call.callGuest(8, 0x217dc0, 0x2193b8)) // DrawMenuNumber
            return;
    L2193b8:
        r[16] = r[2];
        r[3].ud[0] = sx(DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x54));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[3].uw[0];
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[16].uw[0] - 0xa;
        r[2].ud[0] = sx(r[18].uw[0] + 0x5);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[3].uw[0];
        r[4].ud[0] = sx(world().stayTexture);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[17];
        if (call.callGuest(8, 0x22cf20, 0x219408)) // DrawMenu2DSprite
            return;
    L219408:
        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[19].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[5].ud[0] = sx(r[16].uw[0] - 0x7);
        r[6].ud[0] = sx(r[18].uw[0] + 0x5);
        r[7].ud[0] = sx(world().stayTexture);
        r[8].ud[0] = sx(call.sp() + 0x50);
        r[9].ud[0] = 1;
        r[10] = r[17];
        if (call.callGuest(8, 0x217dc0, 0x219434)) // DrawMenuNumber
            return;
    L219434:
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x2192f0, 0x2193b8, 0x219408, 0x219434);
}
