// The title overlay's texture animations. setTexAnime (0x1DBB8A0, through MoveImageTest) and setTexAnim
// (0x1DC3AD0, through MGMoveImage) copy a 64-pixel-wide band of one texture (its frame times 64 down) into another
// every frame; setCloudTexScroll (0x1DB8550, through MoveImageTest) scrolls the cloud texture by copying it in two
// bands. All work from the textures' GS base pointers: the port runs both copies natively (runtime/dc_native.cpp maps
// each base to its native texture record and copies there; no GS). Each also holds a VIF1 packet's build (sceVif1Pk*)
// that its first jump skips and that the port retires (reaching one throws): kept only for the resumes. Their phases
// and positions left guest RAM for the native world (world.h: titleTexAnime..., titleTexAnim..., cloudScroll...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void setTexAnime(): textures 0x1DDEB68 (destination) and 0x1DDEB70 (source); the band at the phase (from 0, up
    // by 0.5 a frame, back to 0 past 7) moved by MoveImageTest(0, dst base, dst width, 0, rect, src base, src width,
    // 0) with rect (0, 64 * (int)phase, 64, 64) at sp + 0x80. The dead packet's tag at sp + 0x70 (from 0x1DD77B0).
    DC_OVERLAY_FUNCTION(title, 0x1dbb8a0, "setTexAnime__Fv", void, setTexAnime, ())
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x80);
        World &w = world();
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd77b0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddeb68 /* "i01e01" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x1ddeb70 /* "i01e01_a" */, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = *Pointer<uint32_t>(texture2 + 40) & 16383;
        int n2 = int(*Pointer<uint64_t>(texture2 + 40) >> 14) & 63;
        int n3 = *Pointer<uint32_t>(texture22 + 40) & 16383;
        int n4 = int(*Pointer<uint64_t>(texture22 + 40) >> 14) & 63;
        if (!w.titleTexAnimeStarted)
        {
            w.titleTexAnimePhase = 0.0f;
            w.titleTexAnimeStarted = 1;
        }
        int fptosi2 = fptosi(w.titleTexAnimePhase);
        intRect->x = 0;
        intRect->y = fptosi2 << 6;
        intRect->w = 64;
        intRect->h = 64;
        for (uint32_t n5 = 0; n5 < 3; n5++)
            *Pointer<uint64_t>(frame + 0 + 8 * n5) = 0;
        MoveImageTest(0, n3, n4, 0, intRect, n, n2, 0, *Pointer<uint64_t>(frame + 0), *Pointer<uint64_t>(frame + 0x8), *Pointer<uint64_t>(frame + 0x10));
        Float f2 = w.titleTexAnimePhase + 0.5f;
        w.titleTexAnimePhase = f2;
        if (f2 <= 7.0f)
            return;
        w.titleTexAnimePhase = 0.0f;
    }

    // void setTexAnim(): the phase (up by gp - 0x7D64's while under 7, else back to 0) as an int is the frame;
    // textures 0x1DDF9E8 and 0x1DDF9F0; MGMoveImage(dst TEX0, rect (0, 64 * frame, 64, 64) at sp + 0x20, src TEX0,
    // 0, 0, 0). Two dead packets (their tag from 0x1C752C0), one before and one after.
    DC_OVERLAY_FUNCTION(title, 0x1dc3ad0, "setTexAnim__Fv", void, setTexAnim_title, ())
    {
        Frame<0x30> frame;
        Pointer<IntRect> intRect(frame + 0x20);
        World &w = world();
        Float titleTexAnimPhase = w.titleTexAnimPhase;
        if (titleTexAnimPhase < 7.0f)
            w.titleTexAnimPhase = titleTexAnimPhase + 0.2f;
        else
            w.titleTexAnimPhase = 0.0f;
        w.titleTexAnimFrame = fptosi(w.titleTexAnimPhase);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddf9e8 /* "e01b23" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x1ddf9f0 /* "e01b22" */, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        intRect->x = 0;
        intRect->y = w.titleTexAnimFrame << 6;
        intRect->w = 64;
        intRect->h = 64;
        MGMoveImage(texture2 + 40, intRect, texture22 + 40, 0, 0, 0);
    }
    // void setCloudTexScroll(): the cloud texture's scroll: the position runs down from 126 by 0.5 a frame (back to
    // 126 at 0); as an int it splits 0x1DDDF98's 128-line texture into the two bands moved into 0x1DDDF90's by
    // MoveImageTest (from the GS base pointers, which the port maps to its texture records): lines from the
    // position on to the top, then (when it is not 0) the lines above it to the bottom. The dead packet's tag at sp
    // + 0x70 (from 0x1DD67D0).
    DC_OVERLAY_FUNCTION(title, 0x1db8550, "setCloudTexScroll__Fv", void, setCloudTexScroll, ())
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        World &w = world();
        if (!w.cloudScrollLineStarted)
        {
            w.cloudScrollLine = 0;
            w.cloudScrollLineStarted = 1;
        }
        if (!w.cloudScrollStarted)
        {
            w.cloudScroll = 0.0f;
            w.cloudScrollStarted = 1;
        }
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd67d0);
        Float cloudScroll = w.cloudScroll;
        if (cloudScroll <= 0.0f)
            w.cloudScroll = 126.0f;
        else
            w.cloudScroll = cloudScroll - 0.5f;
        w.cloudScrollLine = fptosi(w.cloudScroll);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1dddf90 /* "cloud" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x1dddf98 /* "cloudan" */, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = *Pointer<uint32_t>(texture2 + 40) & 16383;
        int n2 = *Pointer<uint32_t>(texture22 + 40) & 16383;
        int n3 = int(*Pointer<uint64_t>(texture2 + 40) >> 14) & 63;
        int n4 = int(*Pointer<uint64_t>(texture22 + 40) >> 14) & 63;
        int cloudScrollLine = w.cloudScrollLine;
        if (cloudScrollLine != 128)
        {
            intRect->x = 0;
            intRect->y = cloudScrollLine;
            intRect->w = 128;
            intRect->h = 128 - cloudScrollLine;
            MoveImageTest(0, n2, n4, 0, intRect, n, n3, 0, 0, 0, 0);
        }
        int cloudScrollLine2 = w.cloudScrollLine;
        if (!cloudScrollLine2)
            return;
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 128;
        intRect2->h = cloudScrollLine2;
        MoveImageTest(0, n2, n4, 0, intRect2, n, n3, 0, 0, 128 - cloudScrollLine2, 0);
    }

    // FaceChange(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, CTextureManager::GetTexture, MoveImageTest and others.
    DC_OVERLAY_FUNCTION(title, 0x1dbba90, "FaceChange__Fi", void, FaceChange_title, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        int texIdA = face_2[a0].texIdA;
        if (!texIdA)
            return;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, texIdA, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, face_2[a0].texIdB, -1));
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = uint32_t(texture22->tex0) & 16383;
        int n2 = uint32_t(texture2->tex0) & 16383;
        int n3 = int(texture22->tex0 >> 14) & 63;
        int n4 = int(texture2->tex0 >> 14) & 63;
        face_2[a0].faceIndexA = g_CScript->actors[a0].eyeCell;
        int cellHeightA = face_2[a0].cellHeightA;
        int baseY = face_2[a0].baseY;
        int n5 = cellHeightA * (face_2[a0].faceIndexA + 1);
        intRect->x = 0;
        intRect->y = baseY - n5;
        intRect->w = 128;
        intRect->h = cellHeightA;
        MoveImageTest(0, n, n3, 19, intRect, n2, n4, 19, 0, 128 - cellHeightA - face_2[a0].offsetA, 0);
        Float talkTime = g_CScript->actors[a0].talkTime;
        Float motionSpeed = opScript().motionSpeed;
        if (talkTime < motionSpeed)
        {
            g_CScript->actors[a0].mouthCell = 0;
            g_CScript->actors[a0].talking = 0;
        }
        else
        {
            g_CScript->actors[a0].talkTime = talkTime - motionSpeed;
            if (g_CScript->actors[a0].talking && !(fptosi(100.0f * g_CScript->actors[a0].talkTime) % 6))
            {
                int rand2 = rand();
                int i = rand2 & 3;
                if (rand2 < 0 && i)
                    i -= 4;
                g_CScript->actors[a0].mouthCell = i;
            }
        }
        face_2[a0].faceIndexB = g_CScript->actors[a0].mouthCell;
        int cellHeightB = face_2[a0].cellHeightB;
        int n6 = face_2[a0].baseY - cellHeightB * (face_2[a0].faceIndexB + 1);
        intRect2->x = 128;
        intRect2->y = n6;
        intRect2->w = 128;
        intRect2->h = cellHeightB;
        MoveImageTest(0, n, n3, 19, intRect2, n2, n4, 19, 0, 128 - cellHeightB - face_2[a0].offsetB, 0);
    }
}
