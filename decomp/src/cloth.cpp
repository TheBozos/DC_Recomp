// A cloth's set-up script (a model's CLOTH block): InitCloth reads it command by command (SearchCommand, GetArg)
// through its table of nine (0x2517A0: each a name and its 16 argument kinds; the handlers at 0x251A10), and the
// handlers fill the cloth being built. What they share (the cloth, its last collision bound, the frame it hangs from,
// the allocator) left guest RAM for the native world (world.h: cloth...), so InitCloth and every handler are here,
// written register by register and resumable at each of their calls. The cloth (CCloth) and its bounds (CBound) stay
// the original's.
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
        constexpr uint32_t kAlloc = 0x1278a0, kNew = 0x127b80, kSearchFrame = 0x128700, kPrintf = 0x104698;
        constexpr uint32_t kOne = 0x3f800000; // 1.0f

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }

        // void Command...(void **args) that copies float arguments to the cloth: args[i]'s word to cloth + at[i].
        template <uint32_t... At>
        void floats(const Call &call)
        {
            auto &r = call.ctx->r;
            const uint32_t args = r[4].uw[0];
            uint32_t i = 0;
            for (const uint32_t at : {At...})
            {
                r[3].ud[0] = sx(word(call, args + 4 * i++));
                call.ctx->fu[0] = word(call, r[3].uw[0]);
                r[3].ud[0] = get(world().clothCloth);
                word(call, r[3].uw[0] + at) = call.ctx->fu[0];
            }
        }
    }

    // CCloth *InitCloth(CFrameVu1 *frame, input_str &in, CDataAlloc2<1> *alloc): a 16 x 16 cloth (CCloth(16, 16,
    // 1.0)) made in the allocator, hung from the frame, then the script's commands until none is left (SearchCommand):
    // each one's arguments read (GetArg, into 16 buffers of 256 bytes at sp + 0x30, their pointers at sp + 0x1030)
    // and its handler called. An unknown command or bad arguments are printed. The cloth (0 without a frame or
    // memory). s1 frame, s0 in; the command's index at sp + 0x107C.
    DC_FUNCTION(0x13f9c0, "InitCloth__FP9CFrameVu1R9input_strP14CDataAlloc2<1>", int, InitCloth, (int cframe, int in, int alloc))
    {
        Frame<0x1080> frame;
        World &w = world();
        w.clothAlloc = alloc;
        int operator_new2 = operator_new(34128, CDataAlloc2_1_Alloc(alloc, 2134));
        if (operator_new2)
            operator_new2 = CCloth_construct(operator_new2, 16, 16, 1.0f);
        w.clothCloth = operator_new2;
        w.clothFrame = cframe;
        w.clothBoundTail = 0;
        if (!cframe || !operator_new2)
            return 0;
        SkipSpace2(in);
        for (int i = 0; turn(i < 16); i++)
            Pointer<InitClothFrame>(frame + 0)->args[i] = (i << 8) + (frame + 0) + 48;
        while (turn(SearchCommand2(in, frame + 0x107c)))
        {
            int command = Member(InitClothFrame, command, frame + 0x107c);
            if (command < 9 && command >= 0)
            {
                int arg2 = GetArg2(in, command * 68 + 0x2517a4, frame + 0x1030);
                if (!arg2)
                    break;
                if (arg2 < 0)
                    printf(int(0x2991e8));
                callAt<void>(*Pointer<uint32_t>((Member(InitClothFrame, command, frame + 0x107c) << 2) + 0x251a10), int(frame + 0x1030));
            }
            else
                printf(int(0x2991d0));
        }
        return w.clothCloth;
    }

    // SIZE w h: the cloth's columns and rows (+ 0x2C, + 0x30), each held to 1..16.
    DC_FUNCTION(0x13fb80, "CommandSIZE__FPPv", void, CommandSIZE, (int a0))
    {
        World &w = world();
        uint32_t n = a0;
        int n2 = *Pointer<uint32_t>(*Pointer<uint32_t>(n));
        int n3 = *Pointer<uint32_t>(*Pointer<uint32_t>(n + 4));
        if (n2 <= 0)
            n2 = 1;
        if (n2 >= 17)
            n2 = 16;
        if (n3 <= 0)
            n3 = 1;
        if (n3 >= 17)
            n3 = 16;
        Pointer<CCloth>(w.clothCloth)->rows = n2;
        Pointer<CCloth>(w.clothCloth)->columns = n3;
    }

    // FRAME name: the frame the cloth follows (the hung-from frame's SearchFrame, at cloth + 0x3C); when found, its
    // + 0xB0 set to 2 and the cloth's mesh made from the frame's visual (cloth->vtable[+0x24](visual->vtable[+0x10]
    // (), alloc)).
    DC_FUNCTION(0x13fbe0, "CommandFRAME__FPPv", void, CommandFRAME, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        Pointer<CFrameVu1> frame2(CFrame_SearchFrame(w.clothFrame, a0->args[0]));
        Pointer<CCloth>(w.clothCloth)->anchorFrame = frame2.address;
        if (!frame2)
            return;
        frame2->frame.attr.drawFlags = 2;
        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(frame2));
        int n = callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address));
        Pointer<CCloth> clothCloth(w.clothCloth);
        callAt<void>(Pointer<CClothVtbl>(clothCloth->vtable)->initializeMdt, int(clothCloth.address), n, int(w.clothAlloc));
    }

    // NORMAL n, WINDEFFECT w; FOLLOW x y z, K x y z, GRAVITY x y z: the cloth's floats.
    DC_FUNCTION(0x13fc60, "CommandNORMAL__FPPv", void, CommandNORMAL, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth) + 0x58) = *args[0];
    }
    DC_FUNCTION(0x13fc80, "CommandFOLLOW__FPPv", void, CommandFOLLOW, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth) + 0xd0) = *args[0];
        *Pointer<float>(get(world().clothCloth) + 0xd4) = *args[1];
        *Pointer<float>(get(world().clothCloth) + 0xd8) = *args[2];
    }
    DC_FUNCTION(0x13fcc0, "CommandK__FPPv", void, CommandK, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth) + 0xe0) = *args[0];
        *Pointer<float>(get(world().clothCloth) + 0xe4) = *args[1];
        *Pointer<float>(get(world().clothCloth) + 0xe8) = *args[2];
    }
    DC_FUNCTION(0x13fd00, "CommandWINDEFFECT__FPPv", void, CommandWINDEFFECT, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth) + 0x54) = *args[0];
    }
    DC_FUNCTION(0x13fd20, "CommandGRAVITY__FPPv", void, CommandGRAVITY, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth) + 0xc0) = *args[0];
        *Pointer<float>(get(world().clothCloth) + 0xc4) = *args[1];
        *Pointer<float>(get(world().clothCloth) + 0xc8) = *args[2];
    }

    // POLYDIVE flags: up to 16 characters, each one other than '0' setting its column's flag (cloth + 0x7110 + 4i).
    DC_FUNCTION(0x13fd60, "CommandPOLYDIVE__FPPv", void, CommandPOLYDIVE, (int a0))
    {
        int i = *Pointer<uint32_t>(a0);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 16)
                return;
            loopTurned();
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                return;
            *Pointer<uint32_t>((i2 << 2) + world().clothCloth + 28944) = (n ^ 48) != 0;
            i++;
            i2++;
        }
    }

    // BOUND frame m00 m01 m02 ... m32 radius: a collision bound (CBound(1, 1, 1), 0x130 bytes in the allocator) on the
    // named frame, its matrix from the 12 floats (rows at sp + 0x60, w 1 but the last 0; SetDir), its size the last
    // row's (+ 0x10..), the size's inverses where positive (+ 0x20..), its radius (+ 0x30); appended to the cloth's
    // bounds (the first at cloth + 0x44, each the previous's + 0). s2 args, s1 the bound, s0 the argument read.
    DC_FUNCTION(0x13fdb0, "CommandBOUND__FPPv", void, CommandBOUND, (int a0))
    {
        Frame<0xa0> frame;
        World &w = world();
        Pointer<CBound> operator_new2(operator_new(304, CDataAlloc2_1_Alloc(w.clothAlloc, 20)));
        if (operator_new2)
            operator_new2 = Pointer<CBound>(CBound_construct(operator_new2, 1.0f, 1.0f, 1.0f));
        if (!operator_new2)
            return;
        int i = 1;
        int frame2 = CFrame_SearchFrame(w.clothFrame, *Pointer<uint32_t>(a0));
        if (!frame2)
            return;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int n = (i2 << 4) + (frame + 0);
            *Pointer<uint32_t>(n + 96) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + (i << 2)));
            *Pointer<uint32_t>(n + 100) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + ((i + 1) << 2)));
            *Pointer<uint32_t>(n + 104) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + ((i + 2) << 2)));
            i += 3;
            *Pointer<uint32_t>(n + 108) = kOne;
        }
        *Pointer<uint32_t>(frame + 0x6c) = 0;
        int n2 = frame + 0x90;
        int n3 = frame + 0x94;
        CBound_SetDir3(operator_new2, frame2, frame + 0x70, frame + 0x80, frame + 0x60, asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
        Float f = asFloat(*Pointer<uint32_t>(frame + 0x98));
        Float f2 = asFloat(*Pointer<uint32_t>(n3));
        Float f3 = asFloat(*Pointer<uint32_t>(n2));
        operator_new2->sizeX = f3.bits;
        operator_new2->sizeY = f2.bits;
        operator_new2->sizeZ = f.bits;
        if (asFloat(*Pointer<uint32_t>(operator_new2.address + 16)) > 0.0f)
            *Pointer<uint32_t>(operator_new2.address + 32) = (1.0f / f3).bits;
        if (asFloat(*Pointer<uint32_t>(operator_new2.address + 20)) > 0.0f)
            *Pointer<uint32_t>(operator_new2.address + 36) = (1.0f / f2).bits;
        if (asFloat(*Pointer<uint32_t>(operator_new2.address + 24)) > 0.0f)
            *Pointer<uint32_t>(operator_new2.address + 40) = (1.0f / f).bits;
        operator_new2->word30 = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + (i << 2)));
        int clothBoundTail = w.clothBoundTail;
        if (clothBoundTail)
            *Pointer<uint32_t>(clothBoundTail) = operator_new2.address;
        else
            Pointer<CCloth>(w.clothCloth)->bounds = operator_new2.address;
        w.clothBoundTail = operator_new2.address;
    }

    // GetPackFileExt(unsigned int *, char *, unsigned int **, int, int *, char **): it calls GetPackFile, strcasecmp.
    DC_FUNCTION(0x13f870, "GetPackFileExt__FPUiPcPPUiiPiPPc", int, GetPackFileExt, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xb0> frame;
        int i, i2, packFile3, name, n, n2;
        i = 0;
        i2 = 0;
        do
        {
            packFile3 = GetPackFile3(a0, i2, frame + 0xac, frame + 0xa8);
            if (!packFile3)
                return i;
            name = Member(GetPackFileExtFrame, name, frame + 0xac);
            for (;;)
            {
                n = int8_t(*Pointer<uint8_t>(name));
                if (!n)
                    goto L1;
                loopTurned();
                if (int8_t(n) == 46)
                    break;
                name++;
            }
            name++;
        L1:
            if (!strcasecmp(a1, name))
            {
                n2 = i << 2;
                *Pointer<uint32_t>(a2 + n2) = packFile3;
                if (a5)
                    *Pointer<uint32_t>(a5 + n2) = Member(GetPackFileExtFrame, name, frame + 0xac);
                if (a4)
                    *Pointer<uint32_t>(a4 + n2) = Member(GetPackFileExtFrame, size, frame + 0xa8);
                i++;
                if (i >= a3)
                    return i;
            }
            i2++;
        } while (turn(true));
    }

    // GetArg(input_str &, int *, void **): it calls SkipSpace, CheckChar, strcpy, atoi, atof, dptofp.
    DC_FUNCTION(0x140000, "GetArg__FR9input_strPiPPv", int, GetArg2, (Pointer<InputText> a0, int a1, int a2))
    {
        Frame<0x180> frame;
        if (!SkipSpace2(a0))
            return 0;
        int i = 0;
        int n;
        do
        {
            n = i;
            i++;
        } while (turn(int(*Pointer<uint32_t>(a1 + (n << 2))) >= 0));
        int i2 = 0;
        int token;
        int n8;
        int token2;
        int n9;
        for (;;)
        {
            if (i2 >= i - 1)
                return 1;
            loopTurned();
            int i3 = 0;
            if (!SkipSpace2(a0))
                return 0;
            do
            {
                int pos = a0->pos;
                int n2 = *Pointer<uint8_t>(a0->text + pos);
                a0->pos = pos + 1;
                int n3 = 1;
                if (int(a0->size) < int(a0->pos))
                    n3 = 0;
                if (!n3)
                    return 0;
                if (n2 == 44 || !CheckChar2(int8_t(n2)))
                    break;
                Pointer<ClothGetArgFrame>(i3 + (frame + 0))->token[0] = n2;
                i3++;
            } while (turn(true));
            Pointer<ClothGetArgFrame>(i3 + (frame + 0))->token[0] = 0;
            int n4 = i2 << 2;
            int n5 = *Pointer<uint32_t>(a1 + n4);
            if (n5 != 2)
            {
                int i4 = 1;
                if (n5 != 1)
                {
                    if (n5)
                        return -1;
                    if (int8_t(Member(ClothGetArgFrame, token[0], frame + 0x80)) != 34)
                        return -1;
                    int n6;
                    do
                    {
                        n6 = i4 + (frame + 0) + 128;
                        int n7 = int8_t(*Pointer<uint8_t>(n6));
                        if (n7 == 34)
                            break;
                        if (!n7)
                            return -1;
                        i4++;
                    } while (turn(true));
                    *Pointer<uint8_t>(n6) = 0;
                    strcpy(*Pointer<uint32_t>(a2 + n4), frame + 0x81);
                }
                else
                {
                    int i5 = 0;
                    for (;;)
                    {
                        token = int8_t(Pointer<ClothGetArgFrame>(i5 + (frame + 0))->token[0]);
                        if (!token)
                            break;
                        loopTurned();
                        n8 = int8_t(token);
                        if (n8 < 48 || n8 >= 58)
                            return -1;
                        i5++;
                    }
                    int atoi2 = atoi(frame + 0x80);
                    *Pointer<uint32_t>(*Pointer<uint32_t>(a2 + n4)) = atoi2;
                }
            }
            else
            {
                int i6 = 0;
                for (;;)
                {
                    token2 = int8_t(Pointer<ClothGetArgFrame>(i6 + (frame + 0))->token[0]);
                    if (!token2)
                        break;
                    loopTurned();
                    n9 = int8_t(token2);
                    if ((n9 < 48 || n9 >= 58) && n9 != 46 && n9 != 45)
                        return -1;
                    i6++;
                }
                Float dptofp2 = dptofp(atof(frame + 0x80));
                *Pointer<uint32_t>(*Pointer<uint32_t>(a2 + n4)) = dptofp2.bits;
            }
            i2++;
        }
    }

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x140320, "SearchCommand__FR9input_strPi", int, SearchCommand2, (Pointer<InputText> a0, int a1))
    {
        Frame<0x150> frame;
        if (!SkipSpace2(a0))
            return 0;
        int i = 0;
        do
        {
            int pos = a0->pos;
            int n = *Pointer<uint8_t>(a0->text + pos);
            a0->pos = pos + 1;
            int n2 = 1;
            if (int(a0->size) < int(a0->pos))
                n2 = 0;
            if (!n2)
                return 0;
            if (!CheckChar2(int8_t(n)))
                break;
            Pointer<ClothSearchCommandFrame>(i + (frame + 0))->word[0] = n;
            i++;
        } while (turn(true));
        Pointer<ClothSearchCommandFrame>(i + (frame + 0))->word[0] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
            {
                *Pointer<uint32_t>(a1) = 10;
                return 1;
            }
            loopTurned();
            if (!strcmp(*Pointer<uint32_t>(i2 * 68 + 0x2517a0), frame + 0x50))
            {
                *Pointer<uint32_t>(a1) = i2;
                return 1;
            }
            i2++;
        }
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x140470, "SkipSpace__FR9input_str", int, SkipSpace2, (Pointer<InputText> a0))
    {
        int text = a0->text;
        int pos;
        for (pos = a0->pos; turn(pos < int(a0->size)); pos++)
        {
            if (CheckChar2(int8_t(*Pointer<uint8_t>(text + pos))))
                break;
        }
        a0->pos = pos;
        if (pos >= int(a0->size))
            return 0;
        return 1;
    }
}
