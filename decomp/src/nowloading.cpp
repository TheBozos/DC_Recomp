// The "now loading" screen's start: init_now_loading reads its pictures (by the scene: the dungeon's, the town's or the
// 801st, the opening's) and starts the loading animation (VSyncCallBack_Load, which the port hooks); now_loading_off
// skips the next one. The skip and a word it clears left guest RAM for the native world (world.h: nowLoading...); the
// animation's own words stay in guest RAM (VSyncCallBack_Load reads them).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kSprintf = 0x105058, kLoadFile2 = 0x13f3d0, kPictures = 0x1cfb390;
        constexpr uint32_t kFrame = 0xfac0, kDir = 0xfa40, kPath = 0xfa80; // the dir and path at sp + these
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
        int i3 = 0x254030;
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
                    sprintf(int(frame + 0xfa40), int(0x299ba8), languageCode);
                i3 = 0x254070;
                i4 = frame + 0xfa80;
                i5 = 4;
                n = 0x154094;
            }
        }
        int n2 = frame + 0xfa80;
        int n3 = frame + 0xfa40;
        if (scene < 5)
            sprintf(n2, int(0x299bb0), n3, int(scene + 1));
        else if (scene < 100)
            sprintf(n2, int(0x299bc0), n3, scene);
        else
            sprintf(n2, int(0x299bc0), n3, int(scene - 99));
        if (scene == 801)
        {
            sprintf(int(frame + 0xfa80), int(0x299bd0), int(frame + 0xfa40));
            if (!LoadFile2(frame + 0xfa80, i, frame + 0x3c, 0))
                return;
            LoadTexture4(0x299be0, i, kPictures, 6720, 10000);
            LoadTexture4(0x299be8, i, 0x1cfb3e0, 8000, 10100);
        }
        else
        {
            if (!*Pointer<int8_t>(frame + 0xfa80))
                return;
            if (!LoadFile2(frame + 0xfa80, i, frame + 0x3c, 0))
                return;
            LoadTexture3(i, kPictures, 6720, 8000);
        }
        w.loadingTitleNo = scene;
        w.loadingStartCount = 20;
        *Pointer<uint8_t>(0x1cfb240) = 0;
        *Pointer<uint8_t>(0x1cfb241) = 0;
        *Pointer<uint8_t>(0x1cfb242) = 0;
        *Pointer<uint8_t>(0x1cfb243) = 128;
        *Pointer<uint8_t>(0x1cfb330) = 0;
        *Pointer<uint8_t>(0x1cfb331) = 0;
        *Pointer<uint8_t>(0x1cfb332) = 0;
        *Pointer<uint8_t>(0x1cfb333) = 128;
        w.loadingColour = 0;
        w.loadingColourStep = Float(1.0f).bits;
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
        self->seqPool = a1;
        self->seqCount = a2;
    }

    // CActionSeq::ClearSeq(): a leaf (no calls).
    DC_FUNCTION(0x154bc0, "ClearSeq__10CActionSeqFv", void, CActionSeq_ClearSeq, (Pointer<CActionSeq> self))
    {
        self->chara = 0;
        self->moveTail = 0;
        self->moveHead = 0;
        self->moveFrame = 0;
        self->rotMode = 0;
        self->rotDone = 0;
        self->word84 = 0;
        self->rotQueue = 0;
        self->rotFrame = 0;
        self->motionTail = 0;
        self->motionHead = 0;
        self->animeTail = 0;
        self->animeHead = 0;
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
        Pointer<ActSeq> seqPool(self->seqPool);
        int i = 0;
        for (;;)
        {
            if (i >= int(self->seqCount))
                return 0;
            loopTurned();
            if (!seqPool->kind)
            {
                seqPool->next = 0;
                return seqPool.address;
            }
            i++;
            seqPool = Pointer<ActSeq>(seqPool.address + 32);
        }
    }

    // CActionSeq::SyncChara(CCharacter *): it calls CActionSeq::SetPos, CActionSeq::SetRot.
    DC_FUNCTION(0x154c70, "SyncChara__10CActionSeqFP10CCharacter", void, CActionSeq_SyncChara, (Pointer<CActionSeq> self, Pointer<CCharacter> a1))
    {
        Frame<0x50> frame;
        self->chara = a1.address;
        if (!a1)
            return;
        callAt<void>(Pointer<CCharacterVtbl>(a1->vtable)->getPositionPtr, int(a1.address), int(frame + 0x30));
        callAt<void>(Pointer<CCharacterVtbl>(a1->vtable)->getRotationPtr, int(a1.address), int(frame + 0x40));
        CActionSeq_SetPos(self, frame + 0x30);
        CActionSeq_SetRot(self, frame + 0x40);
    }

    // CActionSeq::NextMoveSeq(): it calls CActionSeq::GetNextSeq.
    DC_FUNCTION(0x154d00, "NextMoveSeq__10CActionSeqFv", int, CActionSeq_NextMoveSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextSeq(CActionSeq_GetNextSeq(self));
        if (!nextSeq)
            return 0;
        Pointer<ActSeq> moveTail(self->moveTail);
        if (moveTail)
            moveTail->next = nextSeq.address;
        self->moveTail = nextSeq.address;
        nextSeq->next = 0;
        if (self->moveHead)
            return nextSeq.address;
        self->moveHead = nextSeq.address;
        return nextSeq.address;
    }

    // CActionSeq::NextMotionSeq(): it calls CActionSeq::GetNextSeq.
    DC_FUNCTION(0x154d70, "NextMotionSeq__10CActionSeqFv", int, CActionSeq_NextMotionSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextSeq(CActionSeq_GetNextSeq(self));
        if (!nextSeq)
            return 0;
        Pointer<ActSeq> motionTail(self->motionTail);
        if (motionTail)
            motionTail->next = nextSeq.address;
        self->motionTail = nextSeq.address;
        nextSeq->next = 0;
        if (self->motionHead)
            return nextSeq.address;
        self->motionHead = nextSeq.address;
        return nextSeq.address;
    }

    // CActionSeq::NextAnimeSeq(): it calls CActionSeq::GetNextSeq.
    DC_FUNCTION(0x154de0, "NextAnimeSeq__10CActionSeqFv", int, CActionSeq_NextAnimeSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextSeq(CActionSeq_GetNextSeq(self));
        if (!nextSeq)
            return 0;
        Pointer<ActSeq> animeTail(self->animeTail);
        if (animeTail)
            animeTail->next = nextSeq.address;
        self->animeTail = nextSeq.address;
        nextSeq->next = 0;
        if (self->animeHead)
            return nextSeq.address;
        self->animeHead = nextSeq.address;
        return nextSeq.address;
    }

    // CActionSeq::MoveSeq(float *, int): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x154e50, "MoveSeq__10CActionSeqFPfi", void, CActionSeq_MoveSeq2, (int self, int a1, int a2))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 2;
        sceVu0CopyVector(nextMoveSeq.address + 16, a1);
        sceVu0CopyVector(self + 48, a1);
        nextMoveSeq->frames = a2;
    }

    // CActionSeq::MoveSeq(float *, float): it calls DistVector, fptosi, fptodp, _dpfgt, CActionSeq::MoveSeq.
    DC_FUNCTION(0x154ee0, "MoveSeq__10CActionSeqFPff", void, CActionSeq_MoveSeq3, (int self, int a1, Float a2))
    {
        Float f = DistVector2(a1, self + 48) / a2;
        int fptosi2 = fptosi(f);
        int i = fptosi2;
        if (game_dpfgt(fptodp(f - Float(fptosi2)), 0))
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
                Pointer<IntRect>(frame + 0x60)->x = 0;
                Member(IntRect, y, frame + 0x64) = 0;
                Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x180)).bits;
                Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x80)).bits;
                Pointer<IntRect>(frame + 0x50)->x = Float(Float::raw(0x80)).bits;
                Member(IntRect, y, frame + 0x54) = Float(Float::raw(0xa0)).bits;
                Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x180)).bits;
                Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x80)).bits;
                set2DSprite3(0x1cfb370, 0x1cfb390, frame + 0x50, frame + 0x60, fptosi(asFloat(w.loadingColour)) & 255);
                if (!w.loadingCount)
                    w.loadingColour = (asFloat(w.loadingColour) + asFloat(w.loadingColourStep)).bits;
                if (asFloat(w.loadingColour) > 128.0f)
                {
                    w.loadingCount = 120;
                    w.loadingColour = Float(128.0f).bits;
                    w.loadingColourStep = (asFloat(w.loadingColourStep) * -1.0f).bits;
                }
                if (asFloat(w.loadingColour) < 0.0f)
                {
                    w.loadingEnd = 1;
                    w.loadingColour = 0;
                }
                w.loadingCount--;
                if (int(w.loadingCount) < 0)
                    w.loadingCount = 0;
            }
            else
            {
                if (!w.loadingLogoCount)
                {
                    Pointer<IntRect>(frame + 0x20)->x = 0;
                    Member(IntRect, y, frame + 0x24) = 0;
                    Member(IntRect, w, frame + 0x28) = Float(Float::raw(0x1c0)).bits;
                    Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0x40)).bits;
                    Pointer<IntRect>(frame + 0x10)->x = Float(Float::raw(0x60)).bits;
                    Member(IntRect, y, frame + 0x14) = Float(Float::raw(0xc0)).bits;
                    Member(IntRect, w, frame + 0x18) = Float(Float::raw(0x1c0)).bits;
                    Member(IntRect, h, frame + 0x1c) = Float(Float::raw(0x40)).bits;
                    set2DSprite3(0x1cfb370, 0x1cfb390, frame + 0x10, frame + 0x20, fptosi(asFloat(w.loadingColour)) & 255);
                }
                if (w.loadingLogoCount == 1)
                {
                    Pointer<IntRect>(frame + 0x40)->x = 0;
                    Member(IntRect, y, frame + 0x44) = 0;
                    Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x80)).bits;
                    Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x80)).bits;
                    Pointer<IntRect>(frame + 0x30)->x = Float(Float::raw(0x100)).bits;
                    Member(IntRect, y, frame + 0x34) = Float(Float::raw(0xa0)).bits;
                    Member(IntRect, w, frame + 0x38) = Float(Float::raw(0x80)).bits;
                    Member(IntRect, h, frame + 0x3c) = Float(Float::raw(0x80)).bits;
                    set2DSprite3(0x1cfb370, 0x1cfb3e0, frame + 0x30, frame + 0x40, fptosi(asFloat(w.loadingColour)) & 255);
                }
                if (!w.loadingCount)
                    w.loadingColour = (asFloat(w.loadingColour) + 2.0f * asFloat(w.loadingColourStep)).bits;
                if (asFloat(w.loadingColour) > 128.0f)
                {
                    w.loadingCount = 220;
                    w.loadingColour = Float(128.0f).bits;
                    w.loadingColourStep = (asFloat(w.loadingColourStep) * -1.0f).bits;
                }
                if (asFloat(w.loadingColour) < 0.0f)
                {
                    w.loadingCount = 100;
                    w.loadingColour = 0;
                    w.loadingColourStep = (asFloat(w.loadingColourStep) * -1.0f).bits;
                    if (w.loadingLogoCount == 1)
                        w.loadingEnd = 1;
                    w.loadingLogoCount++;
                }
                w.loadingCount--;
                if (int(w.loadingCount) < 0)
                    w.loadingCount = 0;
            }
        }
        w.loadingStartCount--;
        if (int(w.loadingStartCount) < 0)
            w.loadingStartCount = 0;
        *Pointer<uint32_t>(0x2a23b0) = (*Pointer<uint32_t>(0x2a23b0) != 0 ^ 1) & 255;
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
        int n = a2.address + 40;
        sceGsSetDefLoadImage(frame + 0x50, int16_t(a3), int16_t((a2->tex0 << 44) >> 58), int16_t((uint64_t(*Pointer<uint16_t>(a2.address + 42)) << 54) >> 58), 0, 0, int16_t(a2->width), int16_t(a2->height));
        FlushCache();
        sceGsExecLoadImage(frame + 0x50, a2->pixels);
        if (!a2->kind)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a4), 1, 0, 0, 0, 8, 2);
        if (int16_t(a2->kind) == 1)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a4), 1, 0, 0, 0, 16, 16);
        FlushCache();
        if (int16_t(a2->kind) < 2)
            sceGsExecLoadImage(frame + 0x50, a2->palette);
        *Pointer<uint16_t>(n) = (uint16_t(Member(CTexture, tex0, uint32_t(n))) & -16384) | (a3 & 16383);
        *Pointer<uint8_t>(n + 4) = (*Pointer<uint8_t>(n + 4) & -5) | 4;
        Member(CTexture, tex0, uint32_t(n)) = (Member(CTexture, tex0, uint32_t(n)) & 0xfff8001fffffffffull) | (uint64_t(a4 & 16383) << 37);
    }
    DC_REPLACED(0x154770);

    // LoadTexture(TM2_head *, CTexture *, int, int): it calls SetTextureInfo, sceGsSetDefLoadImage, FlushCache,
    // sceGsExecLoadImage.
    DC_FUNCTION(0x154950, "LoadTexture__FP8TM2_headP8CTextureii", void, LoadTexture3, (int a0, Pointer<CTexture> a1, int a2, int a3))
    {
        Frame<0xb0> frame;
        SetTextureInfo(a1, 0x299bf0, a0);
        int n = a1.address + 40;
        sceGsSetDefLoadImage(frame + 0x50, int16_t(a2), int16_t((a1->tex0 << 44) >> 58), int16_t((uint64_t(*Pointer<uint16_t>(a1.address + 42)) << 54) >> 58), 0, 0, int16_t(a1->width), int16_t(a1->height));
        FlushCache();
        sceGsExecLoadImage(frame + 0x50, a1->pixels);
        if (!a1->kind)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a3), 1, 0, 0, 0, 8, 2);
        if (int16_t(a1->kind) == 1)
            sceGsSetDefLoadImage(frame + 0x50, int16_t(a3), 1, 0, 0, 0, 16, 16);
        FlushCache();
        if (int16_t(a1->kind) < 2)
            sceGsExecLoadImage(frame + 0x50, a1->palette);
        *Pointer<uint16_t>(n) = (uint16_t(Member(CTexture, tex0, uint32_t(n))) & -16384) | (a2 & 16383);
        *Pointer<uint8_t>(n + 4) = (*Pointer<uint8_t>(n + 4) & -5) | 4;
        Member(CTexture, tex0, uint32_t(n)) = (Member(CTexture, tex0, uint32_t(n)) & 0xfff8001fffffffffull) | (uint64_t(a3 & 16383) << 37);
    }
    DC_REPLACED(0x154950);
}
