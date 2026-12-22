// The "now loading" screen's start: init_now_loading reads its pictures (by the scene: the dungeon's, the town's or the
// 801st, the opening's) and starts the loading animation (VSyncCallBack_Load, which the port hooks); now_loading_off
// skips the next one. The skip and a word it clears left guest RAM for the native world (world.h: nowLoading...); the
// animation's own words stay in guest RAM (VSyncCallBack_Load reads them).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
    { // the dir and path at sp + these
    }

    // void now_loading_off(): the next init_now_loading skipped.
    DC_FUNCTION(0x153fb0, "now_loading_off__Fv", void, now_loading_off, ())
    {
        world().nowLoadingOff = 1;
    }

    // void init_now_loading(int scene): gp - 0x7920 set; a skip (now_loading_off) spent instead. Else the word at
    // gp - 0x7238 cleared; the directory (0x254030's 64 bytes, at sp + 0xFA40) and, with a language (gp - 0x7968
    // above 0), "<0x299BA8 with it>"; the path (0x254070's 64 bytes, at sp + 0xFA80): below 5 "<0x299BB0 dir,
    // scene + 1>", below 100 "<0x299BC0 dir, scene>", else "<0x299BC0 dir, scene - 99>". Scene 801 reads
    // "<0x299BD0 dir>" into the buffer (sp + 0x40, aligned to 64) and loads its two textures (0x299BE0 at 0x1CFB390,
    // 0x299BE8 at 0x1CFB3E0); others, when the path is set, read it there and load its TM2 at 0x1CFB390. A missing
    // file ends it. Then the scene and 20 frames (gp - 0x7220, gp - 0x7234), the two sprites' colours (0x1CFB240,
    // 0x1CFB330: black, alpha 128), the animation's words (gp - 0x7230..-0x7218) reset and VSyncCallBack_Load
    // (0x154320) set as the vblank callback. A VIF1 packet's start (0x120C08, which the port retires: reaching it
    // throws) after the colours is never run (its jump skips it), kept only for the resumes. Setting the callback
    // waits for the VSync callback to be out (MGInitVSyncCallBack): DC_WAITS.
    DC_FUNCTION(0x153fc0, "init_now_loading__Fi", void, init_now_loading, (int scene))
    {
        Frame<0xfac0> frame;
        World &w = world();
        w.loadingEnd = 1;
        if (w.nowLoadingOff)
        {
            w.nowLoadingOff = 0;
            return;
        }
        int i = frame + 0x40;
        int i2 = i & 63;
        if (i < 0 && i2)
            i2 -= 64;
        if (i2)
            i += 64 - i2;
        w.nowLoadingWord = 0;
        int i3 = 0x254030 /* "img" */;
        int i4 = frame + 0xfa40;
        int i5 = 4;
        uint32_t n = 0x154040;
        for (;;)
        {
            Quad quad = *Pointer<Quad>(i3);
            i3 += 16;
            i5--;
            *Pointer<Quad>(i4) = quad;
            i4 += 16;
            if (i5 > 0)
                loopTurned();
            else
            {
                if (n == 0x154094)
                    break;
                int languageCode = w.languageCode;
                if (languageCode > 0)
                    sprintf(int(frame + 0xfa40), int(0x299ba8 /* "img_%d" */), languageCode);
                i3 = 0x254070;
                i4 = frame + 0xfa80;
                i5 = 4;
                n = 0x154094;
            }
        }
        if (scene < 5)
            sprintf(int(frame + 0xfa80), int(0x299bb0 /* "%s/mt0%d.tm2" */), int(frame + 0xfa40), int(scene + 1));
        else if (scene < 100)
            sprintf(int(frame + 0xfa80), int(0x299bc0 /* "%s/mt%d.tm2" */), int(frame + 0xfa40), scene);
        else
            sprintf(int(frame + 0xfa80), int(0x299bc0 /* "%s/mt%d.tm2" */), int(frame + 0xfa40), int(scene - 99));
        if (scene == 801)
        {
            sprintf(int(frame + 0xfa80), int(0x299bd0 /* "%s/title.img" */), int(frame + 0xfa40));
            if (!LoadFile2(frame + 0xfa80, i, frame + 0x3c, 0))
                return;
            LoadTexture4(0x299be0 /* "SCElogo" */, i, nl_tex, 6720, 10000);
            LoadTexture4(0x299be8 /* "L5logo" */, i, nl_tex2, 8000, 10100);
        }
        else
        {
            if (!*Pointer<int8_t>(frame + 0xfa80))
                return;
            if (!LoadFile2(frame + 0xfa80, i, frame + 0x3c, 0))
                return;
            LoadTexture3(i, nl_tex, 6720, 8000);
        }
        w.loadingTitleNo = scene;
        w.loadingStartCount = 20;
        nowloadDB[256] = 0;
        nowloadDB[257] = 0;
        nowloadDB[258] = 0;
        nowloadDB[259] = 128;
        nowloadDB[496] = 0;
        nowloadDB[497] = 0;
        nowloadDB[498] = 0;
        nowloadDB[499] = 128;
        w.loadingColour = 0.0f;
        w.loadingColourStep = 1.0f;
        w.loadingCount = 0;
        w.loadingLogoCount = 0;
        w.loadingEnd = 0;
        w.loadingVSyncEnd = 1;
        MGInitVSyncCallBack(0x154320);
    }
    DC_WAITS(0x153fc0);

    // CActionSeq::Initialize(ACT_SEQ *, int): it calls CActionSeq::ClearSeq.
    DC_FUNCTION(0x154b30, "Initialize__10CActionSeqFP7ACT_SEQi", void, CActionSeq_Initialize, (Pointer<CActionSeq> self, int a1, int a2))
    {
        CActionSeq_ClearSeq(self);
        self->seqPool = Pointer<ActSeq>(a1);
        self->seqCount = a2;
    }

    // CActionSeq::ClearSeq(): a leaf (no calls).
    DC_FUNCTION(0x154bc0, "ClearSeq__10CActionSeqFv", void, CActionSeq_ClearSeq, (Pointer<CActionSeq> self))
    {
        self->chara = nullptr;
        self->moveTail = nullptr;
        self->moveHead = nullptr;
        self->moveFrame = 0;
        self->rotMode = 0;
        self->rotDone = 0;
        self->word84 = 0;
        self->rotQueue = nullptr;
        self->rotFrame = 0;
        self->motionTail = nullptr;
        self->motionHead = nullptr;
        self->animeTail = nullptr;
        self->animeHead = nullptr;
        self->rotDelay = 0;
        self->animeFrame = 0;
        self->motionTrigger = 0;
        self->motionTriggerWait = 0;
        self->animeTrigger = 0;
        self->animeTriggerWait = 0;
    }

    // CActionSeq::GetNextSeq(): a leaf (no calls).
    DC_FUNCTION(0x154c20, "GetNextSeq__10CActionSeqFv", int, CActionSeq_GetNextSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> seqPool = self->seqPool;
        int i = 0;
        while (turn(i < self->seqCount))
        {
            if (!seqPool->kind)
            {
                seqPool->next = nullptr;
                return seqPool.address;
            }
            i++;
            seqPool = Pointer<ActSeq>(seqPool.address + 32);
        }
        return 0;
    }

    // CActionSeq::SyncChara(CCharacter *): it calls CActionSeq::SetPos, CActionSeq::SetRot.
    DC_FUNCTION(0x154c70, "SyncChara__10CActionSeqFP10CCharacter", void, CActionSeq_SyncChara, (Pointer<CActionSeq> self, Pointer<CCharacter> a1))
    {
        Frame<0x50> frame;
        self->chara = a1;
        if (!a1)
            return;
        callAt<void>(a1->vtable->getPositionPtr, int(a1.address), int(frame + 0x30));
        callAt<void>(a1->vtable->getRotationPtr, int(a1.address), int(frame + 0x40));
        CActionSeq_SetPos(self, frame + 0x30);
        CActionSeq_SetRot(self, frame + 0x40);
    }

    // CActionSeq::NextMoveSeq(): it calls CActionSeq::GetNextSeq.
    DC_FUNCTION(0x154d00, "NextMoveSeq__10CActionSeqFv", int, CActionSeq_NextMoveSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextSeq(CActionSeq_GetNextSeq(self));
        if (!nextSeq)
            return 0;
        Pointer<ActSeq> moveTail = self->moveTail;
        if (moveTail)
            moveTail->next = nextSeq;
        self->moveTail = nextSeq;
        nextSeq->next = nullptr;
        if (self->moveHead)
            return nextSeq.address;
        self->moveHead = nextSeq;
        return nextSeq.address;
    }

    // CActionSeq::NextMotionSeq(): it calls CActionSeq::GetNextSeq.
    DC_FUNCTION(0x154d70, "NextMotionSeq__10CActionSeqFv", int, CActionSeq_NextMotionSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextSeq(CActionSeq_GetNextSeq(self));
        if (!nextSeq)
            return 0;
        Pointer<ActSeq> motionTail = self->motionTail;
        if (motionTail)
            motionTail->next = nextSeq;
        self->motionTail = nextSeq;
        nextSeq->next = nullptr;
        if (self->motionHead)
            return nextSeq.address;
        self->motionHead = nextSeq;
        return nextSeq.address;
    }

    // CActionSeq::NextAnimeSeq(): it calls CActionSeq::GetNextSeq.
    DC_FUNCTION(0x154de0, "NextAnimeSeq__10CActionSeqFv", int, CActionSeq_NextAnimeSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextSeq(CActionSeq_GetNextSeq(self));
        if (!nextSeq)
            return 0;
        Pointer<ActSeq> animeTail = self->animeTail;
        if (animeTail)
            animeTail->next = nextSeq;
        self->animeTail = nextSeq;
        nextSeq->next = nullptr;
        if (self->animeHead)
            return nextSeq.address;
        self->animeHead = nextSeq;
        return nextSeq.address;
    }

    // CActionSeq::MoveSeq(float *, int): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x154e50, "MoveSeq__10CActionSeqFPfi", void, CActionSeq_MoveSeq2, (int self, int a1, int a2))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 2;
        sceVu0CopyVector(int(AddressOf(nextMoveSeq, params[0]).address), a1);
        sceVu0CopyVector(self + 48, a1);
        nextMoveSeq->frames = a2;
    }

    // CActionSeq::MoveSeq(float *, float): it calls DistVector, fptosi, fptodp, _dpfgt, CActionSeq::MoveSeq.
    DC_FUNCTION(0x154ee0, "MoveSeq__10CActionSeqFPff", void, CActionSeq_MoveSeq3, (int self, int a1, Float a2))
    {
        Float f2 = DistVector2(a1, self + 48) / a2;
        int fptosi2 = fptosi(f2);
        int i = fptosi2;
        if (game_dpfgt(fptodp(f2 - Float(fptosi2)), 0))
            i++;
        CActionSeq_MoveSeq2(self, a1, i);
    }

    // CActionSeq::MoveSeq(int): it calls CActionSeq::MoveSeq.
    DC_FUNCTION(0x154f90, "MoveSeq__10CActionSeqFi", void, CActionSeq_MoveSeq, (int self, int a1))
    {
        CActionSeq_MoveSeq2(self, self + 48, a1);
    }

    // VSyncCallBack_Load(int): the loading screen's vblank callback (init_now_loading sets it). The field from the GS
    // CSR (0x12001000, the port's native site), the loading animation's sprites drawn (set2DSprite: the port's native
    // sprites), the buffers swapped; it sets the flag wait_now_loading_vsync spins on (gp - 0x7218). Its VIF1 packet
    // reset (0x120C18, which the port retires) is never run (its jump skips it), kept only for the resumes. It calls
    // sceVif1PkReset, fptosi, set2DSprite, sceVif1PkEnd, sceVif1PkTerminate, sceGsSetHalfOffset, iSyncDCache,
    // sceGsSwapDBuff. The vblank interrupt's callback: like VSyncCallBack, not checked (DC_WAITS).
    DC_FUNCTION(0x154320, "VSyncCallBack_Load__Fi", int, VSyncCallBack_Load, (int a0))
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x10);
        Pointer<IntRect> intRect2(frame + 0x20);
        Pointer<IntRect> intRect3(frame + 0x30);
        Pointer<IntRect> intRect4(frame + 0x40);
        Pointer<IntRect> intRect5(frame + 0x50);
        Pointer<IntRect> intRect6(frame + 0x60);
        World &w = world();
        if (w.loadingEnd)
        {
            w.loadingVSyncEnd = 1;
            return 0;
        }
        w.loadingField = (portSite(0x15434c, {}, 2) & 1 ^ 1) & 255;
        if (!w.loadingStartCount)
        {
            if (w.loadingTitleNo != 801)
            {
                intRect6->x = 0;
                intRect6->y = 0;
                intRect6->w = 384;
                intRect6->h = 128;
                intRect5->x = 128;
                intRect5->y = 160;
                intRect5->w = 384;
                intRect5->h = 128;
                set2DSprite3(nlPacket, nl_tex, intRect5, intRect6, fptosi(w.loadingColour) & 255);
                if (!w.loadingCount)
                    w.loadingColour += w.loadingColourStep;
                if (w.loadingColour > 128.0f)
                {
                    w.loadingCount = 120;
                    w.loadingColour = 128.0f;
                    w.loadingColourStep *= -1.0f;
                }
                if (w.loadingColour < 0.0f)
                {
                    w.loadingEnd = 1;
                    w.loadingColour = 0.0f;
                }
                w.loadingCount--;
                if (w.loadingCount < 0)
                    w.loadingCount = 0;
            }
            else
            {
                if (!w.loadingLogoCount)
                {
                    intRect2->x = 0;
                    intRect2->y = 0;
                    intRect2->w = 448;
                    intRect2->h = 64;
                    intRect->x = 96;
                    intRect->y = 192;
                    intRect->w = 448;
                    intRect->h = 64;
                    set2DSprite3(nlPacket, nl_tex, intRect, intRect2, fptosi(w.loadingColour) & 255);
                }
                if (w.loadingLogoCount == 1)
                {
                    intRect4->x = 0;
                    intRect4->y = 0;
                    intRect4->w = 128;
                    intRect4->h = 128;
                    intRect3->x = 256;
                    intRect3->y = 160;
                    intRect3->w = 128;
                    intRect3->h = 128;
                    set2DSprite3(nlPacket, nl_tex2, intRect3, intRect4, fptosi(w.loadingColour) & 255);
                }
                if (!w.loadingCount)
                    w.loadingColour += 2.0f * w.loadingColourStep;
                if (w.loadingColour > 128.0f)
                {
                    w.loadingCount = 220;
                    w.loadingColour = 128.0f;
                    w.loadingColourStep *= -1.0f;
                }
                if (w.loadingColour < 0.0f)
                {
                    w.loadingCount = 100;
                    w.loadingColour = 0.0f;
                    w.loadingColourStep *= -1.0f;
                    if (w.loadingLogoCount == 1)
                        w.loadingEnd = 1;
                    w.loadingLogoCount++;
                }
                w.loadingCount--;
                if (w.loadingCount < 0)
                    w.loadingCount = 0;
            }
        }
        w.loadingStartCount--;
        if (w.loadingStartCount < 0)
            w.loadingStartCount = 0;
        *DBuffID = (*DBuffID != 0 ^ 1) & 255;
        w.loadingVSyncEnd = 1;
        return 0;
    }
    DC_WAITS(0x154320);

    // CActionSeq::CActionSeq(): it calls CActionSeq::Initialize.
    DC_FUNCTION(0x154b80, "__ct__10CActionSeqFv", int, CActionSeq_construct, (int self))
    {
        CActionSeq_Initialize(self, 0, 0);
        return self;
    }

    // LoadTexture(char *, unsigned char *, CTexture *, int, int): it calls SetTextureInfo, sceGsSetDefLoadImage,
    // FlushCache, sceGsExecLoadImage.
    DC_FUNCTION(0x154770, "LoadTexture__FPcPUcP8CTextureii", void, LoadTexture4, (int a0, int a1, Pointer<CTexture> a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        SetTextureInfo2(a2, a0, a1);
        sceGsSetDefLoadImage(frame + 0x50, int16_t(a3), int16_t((a2->tex0 << 44) >> 58), int16_t((uint64_t(*Pointer<uint16_t>(a2.address + 42)) << 54) >> 58), 0, 0, a2->width, a2->height);
        FlushCache();
        sceGsExecLoadImage(frame + 0x50, a2->pixels);
        if (!a2->kind)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a4), 1, 0, 0, 0, 8, 2);
        if (a2->kind == 1)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a4), 1, 0, 0, 0, 16, 16);
        FlushCache();
        if (a2->kind < 2)
            sceGsExecLoadImage(frame + 0x50, a2->palette);
        *Pointer<uint16_t>(int(AddressOf(a2, tex0).address)) = (uint16_t(a2->tex0) & -16384) | (a3 & 16383);
        *Pointer<uint8_t>(a2.address + 44) = (*Pointer<uint8_t>(a2.address + 44) & -5) | 4;
        a2->tex0 = (a2->tex0 & 0xfff8001fffffffffull) | (uint64_t(a4 & 16383) << 37);
    }
    DC_REPLACED(0x154770);

    // LoadTexture(TM2_head *, CTexture *, int, int): it calls SetTextureInfo, sceGsSetDefLoadImage, FlushCache,
    // sceGsExecLoadImage.
    DC_FUNCTION(0x154950, "LoadTexture__FP8TM2_headP8CTextureii", void, LoadTexture3, (int a0, Pointer<CTexture> a1, int a2, int a3))
    {
        Frame<0xb0> frame;
        SetTextureInfo(a1, 0x299bf0 /* "maptitle" */, a0);
        sceGsSetDefLoadImage(frame + 0x50, int16_t(a2), int16_t((a1->tex0 << 44) >> 58), int16_t((uint64_t(*Pointer<uint16_t>(a1.address + 42)) << 54) >> 58), 0, 0, a1->width, a1->height);
        FlushCache();
        sceGsExecLoadImage(frame + 0x50, a1->pixels);
        if (!a1->kind)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a3), 1, 0, 0, 0, 8, 2);
        if (a1->kind == 1)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a3), 1, 0, 0, 0, 16, 16);
        FlushCache();
        if (a1->kind < 2)
            sceGsExecLoadImage(frame + 0x50, a1->palette);
        *Pointer<uint16_t>(int(AddressOf(a1, tex0).address)) = (uint16_t(a1->tex0) & -16384) | (a2 & 16383);
        *Pointer<uint8_t>(a1.address + 44) = (*Pointer<uint8_t>(a1.address + 44) & -5) | 4;
        a1->tex0 = (a1->tex0 & 0xfff8001fffffffffull) | (uint64_t(a3 & 16383) << 37);
    }
    DC_REPLACED(0x154950);
}
