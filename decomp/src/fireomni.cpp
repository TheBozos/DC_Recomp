// CFireOmni: the fire effect's set-up (FireCreate: its flames' textures and blend tables, made once from the texture
// manager's) and its raster draw (DrawRaster: the flame sprites, set3DSprite and MGRotTransPers3DSprite, with the GS
// alpha and Z registers set in the draw packet: GS packets the original writes in RAM).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // void CFireOmni::FireCreate(): the fire's textures and their blend made.
    DC_ROUTINE(0x1617c0, "FireCreate__9CFireOmniFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1617f4: goto L1617f4;
        case 0x161818: goto L161818;
        case 0x161850: goto L161850;
        case 0x161898: goto L161898;
        case 0x1618dc: goto L1618dc;
        case 0x1618fc: goto L1618fc;
        case 0x161950: goto L161950;
        case 0x161974: goto L161974;
        case 0x16198c: goto L16198c;
        case 0x1619c4: goto L1619c4;
        case 0x161a08: goto L161a08;
        case 0x161a28: goto L161a28;
        case 0x161a7c: goto L161a7c;
        default: break;
        }
        call.open(0xe0, saves);
        r[18] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a0c0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1617f4)) // CTextureManager::GetTexture
            return;
    L1617f4:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[2].uw[0])));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[12] = DC_FIELD(CFireOmni, flameFrame, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x161818)) // fptosi
                    return;
            L161818:
                r[16].ud[0] = r[2].ud[0] & 0x3;
                if (sd(r[2].ud[0]) < 0)
                {
                    if (r[16].ud[0] != 0)
                    {
                        r[16].ud[0] = sx(r[16].uw[0] - 0x4);
                    }
                }
                r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0c8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x161850)) // CTextureManager::GetTexture
                    return;
            L161850:
                r[3].ud[0] = sx(call.sp() + 0xd0);
                dword(call, r[3].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[16].uw[0] << 6;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[17].uw[0] << 6;
                r[2].ud[0] = 0x40;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[2].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0;
                r[2].ud[0] = 0x80;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
                f[12] = DC_FIELD(CFireOmni, scroll, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x161898)) // fptosi
                    return;
            L161898:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
                r[3].ud[0] = 0x80;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = 0x40;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[3].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0d0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1618dc)) // CTextureManager::GetTexture
                    return;
            L1618dc:
                r[16] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0c0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1618fc)) // CTextureManager::GetTexture
                    return;
            L1618fc:
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = sx(call.sp() + 0x70);
                DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = sx(call.sp() + 0x80);
                r[3].ud[0] = half(call, call.sp() + 0xd0);
                r[5].ud[0] = r[3].ud[0] & 0x3fff;
                r[6].ud[0] = static_cast<uint64_t>(sd(((dword(call, call.sp() + 0xd0) << 44) >> 58) << 32) >> 32);
                r[3].ud[0] = half(call, call.sp() + 0xd2);
                r[3].ud[0] = r[3].ud[0] << 54;
                r[7].ud[0] = r[3].ud[0] >> 58;
                r[4].ud[0] = 0;
                r[8] = r[16];
                r[9].ud[0] = sx(call.sp() + 0x50);
                r[10].ud[0] = sx(call.sp() + 0x60);
                r[11] = r[2];
                if (call.callGuest(8, 0x162580, 0x161950)) // blendTextuer
                    return;
            L161950:
                goto L161a7c;
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0c8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x161974)) // CTextureManager::GetTexture
                return;
        L161974:
            r[3].ud[0] = sx(call.sp() + 0xd8);
            r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
            dword(call, r[3].uw[0]) = r[2].ud[0];
            f[12] = DC_FIELD(CFireOmni, flameFrame, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x16198c)) // fptosi
                return;
        L16198c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0] << 6;
            r[2].ud[0] = 0x40;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = 0;
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            f[12] = DC_FIELD(CFireOmni, scroll, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1619c4)) // fptosi
                return;
        L1619c4:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
            r[3].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = 0x40;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0d0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x161a08)) // CTextureManager::GetTexture
                return;
        L161a08:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0c0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x161a28)) // CTextureManager::GetTexture
                return;
        L161a28:
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = sx(call.sp() + 0xb0);
            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = sx(call.sp() + 0xc0);
            r[3].ud[0] = half(call, call.sp() + 0xd8);
            r[5].ud[0] = r[3].ud[0] & 0x3fff;
            r[6].ud[0] = static_cast<uint64_t>(sd(((dword(call, call.sp() + 0xd8) << 44) >> 58) << 32) >> 32);
            r[3].ud[0] = half(call, call.sp() + 0xda);
            r[3].ud[0] = r[3].ud[0] << 54;
            r[7].ud[0] = r[3].ud[0] >> 58;
            r[4].ud[0] = 0;
            r[8] = r[16];
            r[9].ud[0] = sx(call.sp() + 0x90);
            r[10].ud[0] = sx(call.sp() + 0xa0);
            r[11] = r[2];
            if (call.callGuest(8, 0x162580, 0x161a7c)) // blendTextuer
                return;
        }
    L161a7c:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1617c0, 0x1617f4, 0x161818, 0x161850, 0x161898, 0x1618dc, 0x1618fc, 0x161950, 0x161974, 0x16198c,
               0x1619c4, 0x161a08, 0x161a28, 0x161a7c);

    // void CFireOmni::DrawRaster(): the fire's flames drawn as sprites.
    DC_FUNCTION(0x162310, "DrawRaster__9CFireOmniFv", void, CFireOmni_DrawRaster, (Pointer<CFireOmni> self))
    {
        Frame<0xf0> frame;
        Pointer<FVector>(frame + 0x60)->x = self->posX;
        Member(FVector, y, frame + 0x64) = (3.0f + asFloat(self->posY)).bits;
        Member(FVector, z, frame + 0x68) = self->posZ;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        if (MGRotTransPers3DSprite(frame + 0x70, frame + 0x80, frame + 0x60, 15.0f, 16.0f, 0) != 1)
            return;
        int x = Pointer<IntVector>(frame + 0x70)->x;
        int n = (x - 27648) >> 4;
        int y = Member(IntVector, y, frame + 0x74);
        int n2 = (y - 30976) >> 3;
        int n3 = (int(*Pointer<uint32_t>(frame + 0x80) - x)) >> 4;
        int i = (int(*Pointer<uint32_t>(frame + 0x84) - y)) >> 4 >> 1;
        if (n + n3 >= 640 && n < 640)
            n3 = 639 - n;
        if (n < 0)
        {
            int n4 = n + n3;
            if (n4 > 0)
            {
                n3 = n4;
                n = 0;
            }
        }
        if (n2 <= 0)
        {
            i += n2 >> 1;
            n2 = 0;
        }
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1));
        *Pointer<uint64_t>(frame + 0xe8) = texture2->tex0;
        Pointer<IntRect>(frame + 0xb0)->x = 0;
        Member(IntRect, y, frame + 0xb4) = 0;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x40)).bits;
        Pointer<IntRect>(frame + 0xa0)->x = 0;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = n3;
        Member(IntRect, h, frame + 0xac) = i;
        Pointer<IntRect>(frame + 0x90)->x = n;
        Member(IntRect, y, frame + 0x94) = n2 >> 1;
        Member(IntRect, w, frame + 0x98) = n3;
        Member(IntRect, h, frame + 0x9c) = i;
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29a0e8, -1);
        blendTextuerTest(0, *Pointer<uint16_t>(frame + 0xe8) & 16383, (*Pointer<uint64_t>(frame + 0xe8) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xea)) << 54) >> 58, frame + 0x90, texture22, frame + 0xa0, frame + 0xb0, Float(int(Member(IntVector, z, frame + 0x78)) >> 4), asFloat(self->rasterPhase));
        Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x1)).bits;
        Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x1)).bits;
        Member(IntRect, w, frame + 0xd8) = n3 - 2;
        Member(IntRect, h, frame + 0xdc) = i - 2;
        Pointer<IntRect>(frame + 0xc0)->x = n;
        Member(IntRect, y, frame + 0xc4) = n2;
        Member(IntRect, w, frame + 0xc8) = n3;
        Member(IntRect, h, frame + 0xcc) = i << 1;
        set2DSprite(0, CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1), frame + 0xc0, frame + 0xd0);
    }

    // void CFireOmni::DrawFire(int, int, CCamera *, float *, float, int, float): the fire drawn: its flames as 3D
    // sprites with fog, their blend (blendTextuer) and the GS registers set in the packet.
    DC_FUNCTION(0x161ac0, "DrawFire__9CFireOmniFiiP7CCameraPffif", void, CFireOmni_DrawFire, (Pointer<CFireOmni> self, int a1, int a2, int a3, int a4, Float a5, int a6, Float a7))
    {
        Frame<0x170> frame;
        if (!self->texSet)
        {
            if (!self->texture0)
                self->texture0 = CTextureManager_GetTexture2(0x1c75870, 0x29a0d8, -1);
            if (!self->texture1)
                self->texture1 = CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1);
        }
        CCamera_GetPos(a3, frame + 0x90);
        CCamera_GetRef(a3, frame + 0xa0);
        int n = frame + 0x90;
        sceVu0SubVector(n, n, frame + 0xa0);
        int n2 = frame + 0x90;
        sceVu0Normalize(n2, n2);
        int n3 = frame + 0x90;
        sceVu0ScaleVector(n3, n3, a7);
        Member(FireOmniDrawFireFrame, fog, frame + 0x16c) = *Pointer<uint32_t>(0x2a1ef8);
        if (a6 & 1)
        {
            Pointer<FVector>(frame + 0xd0)->x = self->posX;
            Member(FVector, y, frame + 0xd4) = (asFloat(*Pointer<uint32_t>(0x2a19dc)) + asFloat(self->posY)).bits;
            Member(FVector, z, frame + 0xd8) = self->posZ;
            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
            if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, frame + 0xd0, 18.0f * a5, 9.0f * a5, 1) == 1)
            {
                Pointer<IntRect>(frame + 0x120)->x = 0;
                Member(IntRect, y, frame + 0x124) = 0;
                Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x40)).bits;
                Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x40)).bits;
                set3DSpriteFog(0, self->texture0, frame + 0x120, frame + 0xe0, frame + 0xf0, frame + 0x16c);
                Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0x2)).bits;
                Member(IntRect, y, frame + 0x134) = Float(Float::raw(0x2)).bits;
                Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x7c)).bits;
                Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x7c)).bits;
                set3DSpriteFog(0, self->texture1, frame + 0x130, frame + 0xe0, frame + 0xf0, frame + 0x16c);
            }
        }
        if (a6 & 2)
        {
            self->drawCount++;
            srand(int16_t(self->seed));
            if (int(self->drawCount) >= 5)
            {
                int rand2 = rand();
                Float f = 1.0f + asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(rand2) / 2.1474836e+09f;
                self->flickerW = f.bits;
                self->flickerH = f.bits;
                self->drawCount = 0;
            }
            Pointer<FVector>(frame + 0xd0)->x = self->posX;
            int n4 = frame + 0xd4;
            Member(FVector, y, uint32_t(n4)) = (asFloat(*Pointer<uint32_t>(0x2a19dc)) + asFloat(self->posY)).bits;
            int n5 = frame + 0xd8;
            Member(FVector, z, uint32_t(n5)) = self->posZ;
            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
            if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, frame + 0xd0, 45.0f * asFloat(self->flickerW) * a5, 45.0f * asFloat(self->flickerH) * a5 / 2.0f, 1) == 1)
            {
                Member(FireOmniDrawFireFrame, cornerB.x, frame + 0x100) = Member(FireOmniDrawFireFrame, spriteMax.x, frame + 0xf0);
                Member(FireOmniDrawFireFrame, cornerB.y, frame + 0x104) = Member(FireOmniDrawFireFrame, spriteMin.y, frame + 0xe4);
                int n6 = frame + 0xe8;
                int n7 = frame + 0x108;
                Member(FireOmniDrawFireFrame, cornerB.z, uint32_t(n7)) = Member(FireOmniDrawFireFrame, spriteMin.z, uint32_t(n6));
                Member(IntVector4, w, frame + 0x10c) = Member(IntVector4, w, frame + 0xec);
                Member(FireOmniDrawFireFrame, cornerC.x, frame + 0x110) = Member(FireOmniDrawFireFrame, spriteMin.x, frame + 0xe0);
                Member(FireOmniDrawFireFrame, cornerC.y, frame + 0x114) = Member(FireOmniDrawFireFrame, spriteMax.y, frame + 0xf4);
                int n8 = frame + 0xf8;
                int n9 = frame + 0x118;
                Member(FireOmniDrawFireFrame, cornerC.z, uint32_t(n9)) = Member(FireOmniDrawFireFrame, spriteMax.z, uint32_t(n8));
                Member(IntVector4, w, frame + 0x11c) = Member(IntVector4, w, frame + 0xfc);
                Pointer<FVector>(frame + 0xd0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + asFloat(Pointer<FVector>(frame + 0x90)->x)).bits;
                Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + asFloat(Member(FVector, y, frame + 0x94))).bits;
                Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) + asFloat(Member(FVector, z, frame + 0x98))).bits;
                Float f2 = 45.0f * a5;
                if (MGRotTransPers3DSprite(frame + 0xb0, frame + 0xc0, frame + 0xd0, f2 + asFloat(self->flickerW), (f2 + asFloat(self->flickerH)) / 2.0f, 0) == 1)
                {
                    int z = Member(FireOmniDrawFireFrame, innerMin.z, frame + 0xb8);
                    Member(FireOmniDrawFireFrame, spriteMax.z, uint32_t(n8)) = z;
                    Member(FireOmniDrawFireFrame, cornerC.z, uint32_t(n9)) = z;
                    Member(FireOmniDrawFireFrame, spriteMin.z, uint32_t(n6)) = z;
                    Member(FireOmniDrawFireFrame, cornerB.z, uint32_t(n7)) = z;
                }
                Pointer<IntRect>(frame + 0x140)->x = 0;
                Member(IntRect, y, frame + 0x144) = 0;
                Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x40)).bits;
                Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x40)).bits;
                set3DSpriteFog2(0, self->texture0, frame + 0x140, frame + 0xe0, frame + 0x100, frame + 0x110, frame + 0xf0, 128);
            }
        }
    }

    // CFireOmni::FireStep(): it calls rand, fptosi.
    DC_FUNCTION(0x1616f0, "FireStep__9CFireOmniFv", void, CFireOmni_FireStep, (Pointer<CFireOmni> self))
    {
        Float f = asFloat(self->flameFrame) - asFloat(*Pointer<uint32_t>(0x2a19c4));
        self->flameFrame = f.bits;
        if (f <= 0.0f)
            self->flameFrame = *Pointer<uint32_t>(0x2a19d8);
        Float f2 = asFloat(self->scroll) + 1.0f;
        self->scroll = f2.bits;
        if (f2 >= 128.0f)
            self->scroll = 0;
        self->seed = fptosi(Float(60000) * Float(rand()) / 2.1474836e+09f);
    }

    // CFireOmni::SetTexture(CTexture *, CTexture *): a leaf (no calls).
    DC_FUNCTION(0x161aa0, "SetTexture__9CFireOmniFP8CTextureP8CTexture", void, CFireOmni_SetTexture, (Pointer<CFireOmni> self, int a1, int a2))
    {
        self->texture0 = a1;
        self->texture1 = a2;
        self->texSet = 1;
    }

    // CFireOmni::RasterStep(): it calls rand.
    DC_FUNCTION(0x162280, "RasterStep__9CFireOmniFv", void, CFireOmni_RasterStep, (Pointer<CFireOmni> self))
    {
        Float f = 2.0f * Float(rand()) / 2.1474836e+09f;
        Float f2 = asFloat(self->rasterPhase) + f;
        self->rasterPhase = f2.bits;
        if (f2 < 8.0f)
            return;
        self->rasterPhase = 0;
    }

    // CWater::CWater(): it calls CVisualVu1::CVisualVu1, CFrameVu1::CFrameVu1.
    DC_FUNCTION(0x1615c0, "__ct__6CWaterFv", void, CWater_construct, (Pointer<CWater> self))
    {
        CVisualVu1_construct(self.address + 112);
        self->visualVtable = 0x2a1660;
        CFrameVu1_construct(self.address + 176);
        self->rows = 0;
        self->columns = 0;
        self->vuDataB = 0;
        self->vuDataA = 0;
        self->word60 = 0;
        self->red = 128;
        self->green = 128;
        self->blue = 128;
        self->alpha = 128;
        self->ripple = *Pointer<uint32_t>(0x2a1870);
        self->damping = *Pointer<uint32_t>(0x2a18e8);
        self->heightScale = 0;
        self->slopeScale = 0;
    }

    // CFireOmni::CFireOmni(): it calls rand, fptosi.
    DC_FUNCTION(0x161650, "__ct__9CFireOmniFv", void, CFireOmni_construct, (Pointer<CFireOmni> self))
    {
        self->rasterPhase = 0;
        self->scroll = 0;
        self->flameFrame = Float(15.0f).bits;
        self->flickerW = 0;
        self->flickerH = 0;
        self->drawCount = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
        self->seed = 0;
        self->word00 = 0;
        self->texture1 = 0;
        self->texture0 = 0;
        self->texSet = 0;
    }

    // blendTextuer(sceVif1Packet *, int, int, int, CTexture *, const CRect<i> &, const CRect<i> &, CTexture *, const
    // CRect<i> &, const CRect<i> &): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x162580,
               "blendTextuer__FP13sceVif1PacketiiiP8CTextureRC8CRect<i>RC8CRect<i>"
               "P8CTextureRC8CRect<i>RC8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1625e8: goto L1625e8;
        case 0x1625f8: goto L1625f8;
        case 0x162608: goto L162608;
        case 0x162620: goto L162620;
        case 0x162634: goto L162634;
        case 0x162648: goto L162648;
        case 0x162660: goto L162660;
        case 0x16269c: goto L16269c;
        case 0x162704: goto L162704;
        case 0x162740: goto L162740;
        case 0x162754: goto L162754;
        case 0x162780: goto L162780;
        case 0x162794: goto L162794;
        case 0x1627bc: goto L1627bc;
        case 0x1627fc: goto L1627fc;
        case 0x162830: goto L162830;
        case 0x162880: goto L162880;
        case 0x162894: goto L162894;
        case 0x1628c0: goto L1628c0;
        case 0x1628d4: goto L1628d4;
        case 0x1628fc: goto L1628fc;
        case 0x16293c: goto L16293c;
        case 0x162974: goto L162974;
        case 0x1629c4: goto L1629c4;
        case 0x1629d8: goto L1629d8;
        case 0x162a10: goto L162a10;
        case 0x162a94: goto L162a94;
        case 0x162aa8: goto L162aa8;
        case 0x162ad4: goto L162ad4;
        case 0x162aec: goto L162aec;
        case 0x162b14: goto L162b14;
        case 0x162b54: goto L162b54;
        case 0x162b8c: goto L162b8c;
        case 0x162bdc: goto L162bdc;
        case 0x162c28: goto L162c28;
        case 0x162c40: goto L162c40;
        case 0x162c58: goto L162c58;
        case 0x162c70: goto L162c70;
        case 0x162c7c: goto L162c7c;
        case 0x162c88: goto L162c88;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[4];
        r[22] = r[5];
        r[23] = r[6];
        r[30] = r[7];
        r[20] = r[8];
        r[19] = r[9];
        r[18] = r[10];
        DC_MEMBER(ArgSpills, r11, call.ram, call.sp() + 0xa4) = r[11].uw[0];
        r[17].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0xd0));
        r[16].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xd8));
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa8);
        if (call.callGuest(8, 0x12f130, 0x1625e8)) // MGGetFBuffTex
            return;
    L1625e8:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x1625f8)) // sceVif1PkCnt
            return;
    L1625f8:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x162608)) // sceVif1PkOpenDirectCode
            return;
    L162608:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x162620)) // sceVif1PkOpenGifTag
            return;
    L162620:
        r[4] = r[21];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x162634)) // sceVif1PkAddGsAD
            return;
    L162634:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x162648)) // sceVif1PkAddGsAD
            return;
    L162648:
        r[2].ud[0] = sx(call.sp() + 0xa8);
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162660)) // sceVif1PkAddGsAD
            return;
    L162660:
        r[2].ud[0] = static_cast<uint64_t>(sd(r[23].ud[0] << 32) >> 32) << 16;
        r[3].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[22].uw[0]) >> 5)) << 32) >> 32) | r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(sd(r[30].ud[0] << 32) >> 32) << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x16269c)) // sceVif1PkAddGsAD
            return;
    L16269c:
        r[2].ud[0] = sx(call.sp() + 0xb0);
        dword(call, r[2].uw[0]) = dword(call, call.gpRelative(-0x7418));
        r[3].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xb0);
        r[4].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[3].ud[0] = (r[3].ud[0] & r[5].ud[0]) | r[4].ud[0];
        DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xb0) = static_cast<uint8_t>(r[3].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0xb2);
        r[3].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = (r[3].ud[0] & r[5].ud[0]) | r[4].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x2;
        r[3].ud[0] = (r[5].ud[0] & sx(0xfffffff9)) | r[4].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162704)) // sceVif1PkAddGsAD
            return;
    L162704:
        r[6].ud[0] = sx(call.sp() + 0xb8);
        dword(call, r[6].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[22].ud[0] = sx(call.sp() + 0xbc);
        r[4].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, r[22].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, r[22].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162740)) // sceVif1PkAddGsAD
            return;
    L162740:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x106;
        if (call.callGuest(8, 0x121028, 0x162754)) // sceVif1PkAddGsAD
            return;
    L162754:
        r[2].ud[0] = word(call, call.sp() + 0xcc);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = (r[2].ud[0] << 16) | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x162780)) // sceVif1PkAddGsAD
            return;
    L162780:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162794)) // sceVif1PkAddGsAD
            return;
    L162794:
        r[3].ud[0] = sx(DC_FIELD(IntRect, y, call.ram, r[18].uw[0]) << 4) << 16;
        r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[18].uw[0]) << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x1627bc)) // sceVif1PkAddGsAD
            return;
    L1627bc:
        r[3].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) << 4) + 0x7900) << 32) >> 32) << 16;
        r[2].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) << 4) + 0x6c00) << 32) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1627fc)) // sceVif1PkAddGsAD
            return;
    L1627fc:
        r[4].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx((r[4].uw[0] + DC_FIELD(IntRect, w, call.ram, r[18].uw[0])) << 4);
        r[2].ud[0] = sx((r[4].uw[0] + DC_FIELD(IntRect, h, call.ram, r[18].uw[0])) << 4) << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162830)) // sceVif1PkAddGsAD
            return;
    L162830:
        r[2].ud[0] = sx(((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[19].uw[0])) << 4) + 0x7900) << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
        r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[19].uw[0])) << 4) + 0x6c00) << 32) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x162880)) // sceVif1PkAddGsAD
            return;
    L162880:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x162894)) // sceVif1PkAddGsAD
            return;
    L162894:
        r[2].ud[0] = word(call, call.sp() + 0xcc);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = (r[2].ud[0] << 16) | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x1628c0)) // sceVif1PkAddGsAD
            return;
    L1628c0:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1628d4)) // sceVif1PkAddGsAD
            return;
    L1628d4:
        r[3].ud[0] = sx(DC_FIELD(IntRect, y, call.ram, r[18].uw[0]) << 4) << 16;
        r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[18].uw[0]) << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x1628fc)) // sceVif1PkAddGsAD
            return;
    L1628fc:
        r[3].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) << 4) + 0x7900) << 32) >> 32) << 16;
        r[2].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) << 4) + 0x6c00) << 32) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x16293c)) // sceVif1PkAddGsAD
            return;
    L16293c:
        r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[18].uw[0])) << 4);
        r[6].ud[0] = r[2].ud[0] | (sx((DC_FIELD(IntRect, y, call.ram, r[18].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[18].uw[0])) << 4) << 16);
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162974)) // sceVif1PkAddGsAD
            return;
    L162974:
        r[2].ud[0] = sx(((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[19].uw[0])) << 4) + 0x7900) << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
        r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[19].uw[0])) << 4) + 0x6c00) << 32) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1629c4)) // sceVif1PkAddGsAD
            return;
    L1629c4:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1629d8)) // sceVif1PkAddGsAD
            return;
    L1629d8:
        r[6].ud[0] = sx(call.sp() + 0xb8);
        dword(call, r[6].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[4].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, r[22].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, r[22].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162a10)) // sceVif1PkAddGsAD
            return;
    L162a10:
        r[2].ud[0] = sx(call.sp() + 0xc0);
        dword(call, r[2].uw[0]) = dword(call, call.gpRelative(-0x7408));
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = (r[5].ud[0] & sx(0xfffffffc)) | r[4].ud[0];
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0);
        r[4].ud[0] = 0 + 0x8;
        r[3].ud[0] = (r[5].ud[0] & sx(0xfffffff3)) | r[4].ud[0];
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0);
        r[6].ud[0] = 0 & 0x3;
        r[3].ud[0] = (r[5].ud[0] & sx(0xffffffcf)) | sx(r[6].uw[0] << 4);
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0);
        r[3].ud[0] = (r[5].ud[0] & sx(0xffffff3f)) | sx(r[6].uw[0] << 6);
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162a94)) // sceVif1PkAddGsAD
            return;
    L162a94:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x162aa8)) // sceVif1PkAddGsAD
            return;
    L162aa8:
        r[2].ud[0] = word(call, call.sp() + 0xcc);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = (r[2].ud[0] << 16) | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x162ad4)) // sceVif1PkAddGsAD
            return;
    L162ad4:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r11, call.ram, call.sp() + 0xa4));
        r[6].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x121028, 0x162aec)) // sceVif1PkAddGsAD
            return;
    L162aec:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4) << 4) << 16;
        r[2].ud[0] = sx(word(call, r[16].uw[0]) << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162b14)) // sceVif1PkAddGsAD
            return;
    L162b14:
        r[3].ud[0] = static_cast<uint64_t>(sd(sx((word(call, r[17].uw[0] + 0x4) << 4) + 0x7900) << 32) >> 32) << 16;
        r[2].ud[0] = static_cast<uint64_t>(sd(sx((word(call, r[17].uw[0]) << 4) + 0x6c00) << 32) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x162b54)) // sceVif1PkAddGsAD
            return;
    L162b54:
        r[3].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = sx((r[3].uw[0] + word(call, r[16].uw[0] + 0x8)) << 4);
        r[6].ud[0] = r[2].ud[0] | (sx((word(call, r[16].uw[0] + 0x4) + word(call, r[16].uw[0] + 0xc)) << 4) << 16);
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162b8c)) // sceVif1PkAddGsAD
            return;
    L162b8c:
        r[2].ud[0] = sx(((word(call, r[17].uw[0] + 0x4) + word(call, r[17].uw[0] + 0xc)) << 4) + 0x7900) << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + word(call, r[17].uw[0] + 0x8)) << 4) + 0x6c00) << 32) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x162bdc)) // sceVif1PkAddGsAD
            return;
    L162bdc:
        r[2].ud[0] = half(call, call.sp() + 0xa8);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[3].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5)) << 32) >> 32);
        r[3].ud[0] = r[3].ud[0] | (((dword(call, call.sp() + 0xa8) << 44) >> 58) << 16);
        r[2].ud[0] = half(call, call.sp() + 0xaa);
        r[2].ud[0] = ((r[2].ud[0] << 54) >> 58) << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x162c28)) // sceVif1PkAddGsAD
            return;
    L162c28:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162c40)) // sceVif1PkAddGsAD
            return;
    L162c40:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162c58)) // sceVif1PkAddGsAD
            return;
    L162c58:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[21];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162c70)) // sceVif1PkAddGsAD
            return;
    L162c70:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x162c7c)) // sceVif1PkCloseGifTag
            return;
    L162c7c:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x162c88)) // sceVif1PkCloseDirectCode
            return;
    L162c88:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x162580, 0x1625e8, 0x1625f8, 0x162608, 0x162620, 0x162634, 0x162648, 0x162660, 0x16269c, 0x162704,
               0x162740, 0x162754, 0x162780, 0x162794, 0x1627bc, 0x1627fc, 0x162830, 0x162880, 0x162894, 0x1628c0,
               0x1628d4, 0x1628fc, 0x16293c, 0x162974, 0x1629c4, 0x1629d8, 0x162a10, 0x162a94, 0x162aa8, 0x162ad4,
               0x162aec, 0x162b14, 0x162b54, 0x162b8c, 0x162bdc, 0x162c28, 0x162c40, 0x162c58, 0x162c70, 0x162c7c,
               0x162c88);
    DC_REPLACED(0x162580);
}
