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
        Pointer<uint64_t> values(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x80);
        World &w = world();
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd77b0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1ddeb68 /* "i01e01" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddeb70 /* "i01e01_a" */, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        int tex = *AddressOf(texture, tex0).as<uint32_t>() & 16383;
        int tex2 = int(texture->tex0 >> 14) & 63;
        int tex3 = *AddressOf(texture2, tex0).as<uint32_t>() & 16383;
        int tex4 = int(texture2->tex0 >> 14) & 63;
        if (!w.titleTexAnimeStarted)
        {
            w.titleTexAnimePhase = 0.0f;
            w.titleTexAnimeStarted = 1;
        }
        int titleTexAnimePhase = fptosi(w.titleTexAnimePhase);
        *intRect = {0, titleTexAnimePhase << 6, 64, 64};
        for (uint32_t n = 0; n < 3; n++)
            values[n] = 0;
        MoveImageTest(0, tex3, tex4, 0, intRect, tex, tex2, 0, values[0], values[1], values[2]);
        Float titleTexAnimePhase2 = w.titleTexAnimePhase + 0.5f;
        w.titleTexAnimePhase = titleTexAnimePhase2;
        if (titleTexAnimePhase2 <= 7.0f)
            return;
        w.titleTexAnimePhase = 0.0f;
    }

    // void setTexAnim(): the phase (up by gp - 0x7D64's while under 7, else back to 0) as an int is the frame;
    // textures 0x1DDF9E8 and 0x1DDF9F0; MGMoveImage(dst TEX0, rect (0, 64 * frame, 64, 64) at sp + 0x20, src TEX0,
    // 0, 0, 0). Two dead packets (their tag from 0x1C752C0), one before and one after.
    DC_OVERLAY_FUNCTION(title, 0x1dc3ad0, "setTexAnim__Fv", void, setTexAnim_title, ())
    {
        World &w = world();
        Float titleTexAnimPhase = w.titleTexAnimPhase;
        if (titleTexAnimPhase < 7.0f)
            w.titleTexAnimPhase = titleTexAnimPhase + 0.2f;
        else
            w.titleTexAnimPhase = 0.0f;
        w.titleTexAnimFrame = fptosi(w.titleTexAnimPhase);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1ddf9e8 /* "e01b23" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x1ddf9f0 /* "e01b22" */, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        MGMoveImage(AddressOf(texture, tex0), Rect(0, w.titleTexAnimFrame << 6, 64, 64), AddressOf(texture2, tex0), 0, 0, 0);
    }
    // void setCloudTexScroll(): the cloud texture's scroll: the position runs down from 126 by 0.5 a frame (back to
    // 126 at 0); as an int it splits 0x1DDDF98's 128-line texture into the two bands moved into 0x1DDDF90's by
    // MoveImageTest (from the GS base pointers, which the port maps to its texture records): lines from the
    // position on to the top, then (when it is not 0) the lines above it to the bottom. The dead packet's tag at sp
    // + 0x70 (from 0x1DD67D0).
    DC_OVERLAY_FUNCTION(title, 0x1db8550, "setCloudTexScroll__Fv", void, setCloudTexScroll, ())
    {
        Frame<0xa0> frame;
        Pointer<Quad> value(frame + 0x70);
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
        *value = *Pointer<Quad>(0x1dd67d0);
        Float cloudScroll = w.cloudScroll;
        if (cloudScroll <= 0.0f)
            w.cloudScroll = 126.0f;
        else
            w.cloudScroll = cloudScroll - 0.5f;
        w.cloudScrollLine = fptosi(w.cloudScroll);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1dddf90 /* "cloud" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x1dddf98 /* "cloudan" */, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        int tex = *AddressOf(texture, tex0).as<uint32_t>() & 16383;
        int tex2 = *AddressOf(texture2, tex0).as<uint32_t>() & 16383;
        int tex3 = int(texture->tex0 >> 14) & 63;
        int tex4 = int(texture2->tex0 >> 14) & 63;
        int cloudScrollLine = w.cloudScrollLine;
        if (cloudScrollLine != 128)
        {
            MoveImageTest(0, tex2, tex4, 0, Rect(0, cloudScrollLine, 128, 128 - cloudScrollLine), tex, tex3, 0, 0, 0, 0);
        }
        int cloudScrollLine2 = w.cloudScrollLine;
        if (!cloudScrollLine2)
            return;
        MoveImageTest(0, tex2, tex4, 0, Rect(0, 0, 128, cloudScrollLine2), tex, tex3, 0, 0, 128 - cloudScrollLine2, 0);
    }

    // FaceChange(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, CTextureManager::GetTexture, MoveImageTest and others.
    DC_OVERLAY_FUNCTION(title, 0x1dbba90, "FaceChange__Fi", void, FaceChange_title, (int actor))
    {
        int texIdA = face_2[actor].texIdA;
        if (!texIdA)
            return;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, texIdA, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, face_2[actor].texIdB, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        int tex = uint32_t(texture2->tex0) & 16383;
        int tex2 = uint32_t(texture->tex0) & 16383;
        int tex3 = int(texture2->tex0 >> 14) & 63;
        int tex4 = int(texture->tex0 >> 14) & 63;
        face_2[actor].faceIndexA = g_CScript->actors[actor].eyeCell;
        int cellHeightA = face_2[actor].cellHeightA;
        int baseY = face_2[actor].baseY;
        int faceIndexA = cellHeightA * (face_2[actor].faceIndexA + 1);
        MoveImageTest(0, tex, tex3, 19, Rect(0, baseY - faceIndexA, 128, cellHeightA), tex2, tex4, 19, 0, 128 - cellHeightA - face_2[actor].offsetA, 0);
        Float talkTime = g_CScript->actors[actor].talkTime;
        Float motionSpeed = opScript().motionSpeed;
        if (talkTime < motionSpeed)
        {
            g_CScript->actors[actor].mouthCell = 0;
            g_CScript->actors[actor].talking = 0;
        }
        else
        {
            g_CScript->actors[actor].talkTime = talkTime - motionSpeed;
            if (g_CScript->actors[actor].talking && !(fptosi(100.0f * g_CScript->actors[actor].talkTime) % 6))
            {
                int n = rand();
                int mouthCell = n & 3;
                if (n < 0 && mouthCell)
                    mouthCell -= 4;
                g_CScript->actors[actor].mouthCell = mouthCell;
            }
        }
        face_2[actor].faceIndexB = g_CScript->actors[actor].mouthCell;
        int cellHeightB = face_2[actor].cellHeightB;
        int y = face_2[actor].baseY - cellHeightB * (face_2[actor].faceIndexB + 1);
        MoveImageTest(0, tex, tex3, 19, Rect(128, y, 128, cellHeightB), tex2, tex4, 19, 0, 128 - cellHeightB - face_2[actor].offsetB, 0);
    }
}
