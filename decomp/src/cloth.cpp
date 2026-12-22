// A cloth's set-up script (a model's CLOTH block): InitCloth reads it command by command (SearchCommand, GetArg)
// through its table of nine (0x2517A0: each a name and its 16 argument kinds; the handlers at 0x251A10), and the
// handlers fill the cloth being built. What they share (the cloth, its last collision bound, the frame it hangs from,
// the allocator) left guest RAM for the native world (world.h: cloth...), so InitCloth and every handler are here,
// written register by register and resumable at each of their calls. The cloth (CCloth) and its bounds (CBound) stay
// the original's.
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
    {
        constexpr uint32_t kOne = 0x3f800000; // 1.0f

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }

    }

    // CCloth *InitCloth(CFrameVu1 *frame, input_str &in, CDataAlloc2<1> *alloc): a 16 x 16 cloth (CCloth(16, 16,
    // 1.0)) made in the allocator, hung from the frame, then the script's commands until none is left (SearchCommand):
    // each one's arguments read (GetArg, into 16 buffers of 256 bytes at sp + 0x30, their pointers at sp + 0x1030)
    // and its handler called. An unknown command or bad arguments are printed. The cloth (0 without a frame or
    // memory). s1 frame, s0 in; the command's index at sp + 0x107C.
    DC_FUNCTION(0x13f9c0, "InitCloth__FP9CFrameVu1R9input_strP14CDataAlloc2<1>", int, InitCloth, (int cframe, int in, int alloc))
    {
        Frame<0x1080> frame;
        Pointer<InitClothFrame> initClothFrame(frame + 0x0);
        World &w = world();
        w.clothAlloc = alloc;
        int operator_new2 = operator_new(34128, CDataAlloc2_1_Alloc(alloc, 2134));
        if (operator_new2)
            operator_new2 = CCloth_construct(operator_new2, 16, 16, 1.0f);
        w.clothCloth = Pointer<CCloth>(operator_new2);
        w.clothFrame = cframe;
        w.clothBoundTail = nullptr;
        if (!cframe || !operator_new2)
            return 0;
        SkipSpace2(in);
        for (int i = 0; turn(i < 16); i++)
            initClothFrame->args[i] = int(AddressOf(initClothFrame, argBuffers[i * 256]).address);
        while (turn(SearchCommand2(in, AddressOf(initClothFrame, command))))
        {
            int command = initClothFrame->command;
            if (command < 9 && command >= 0)
            {
                int arg2 = GetArg2(in, Command_2 + (command * 17 + 1), AddressOf(initClothFrame, args[0]));
                if (!arg2)
                    break;
                if (arg2 < 0)
                    printf(0x2991e8 /* "error!!\n" */);
                callAt<void>(CommandExe_2[initClothFrame->command], frame + 0x1030);
            }
            else
                printf(0x2991d0 /* "unknown command!!\n" */);
        }
        return w.clothCloth.address;
    }

    // SIZE w h: the cloth's columns and rows (+ 0x2C, + 0x30), each held to 1..16.
    DC_FUNCTION(0x13fb80, "CommandSIZE__FPPv", void, CommandSIZE, (int a0))
    {
        World &w = world();
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(a0));
        int n2 = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + 4));
        if (n <= 0)
            n = 1;
        if (n >= 17)
            n = 16;
        if (n2 <= 0)
            n2 = 1;
        if (n2 >= 17)
            n2 = 16;
        w.clothCloth->rows = n;
        w.clothCloth->columns = n2;
    }

    // FRAME name: the frame the cloth follows (the hung-from frame's SearchFrame, at cloth + 0x3C); when found, its
    // + 0xB0 set to 2 and the cloth's mesh made from the frame's visual (cloth->vtable[+0x24](visual->vtable[+0x10]
    // (), alloc)).
    DC_FUNCTION(0x13fbe0, "CommandFRAME__FPPv", void, CommandFRAME, (Pointer<InfoArgs> a0))
    {
        World &w = world();
        Pointer<CFrameVu1> frame2(CFrame_SearchFrame(w.clothFrame, a0->args[0]));
        w.clothCloth->anchorFrame = frame2;
        if (!frame2)
            return;
        frame2->frame.attr.drawFlags = 2;
        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(frame2));
        int n = callAt<int>(visual->vtable->getMDTDataAddress, visual);
        Pointer<CCloth> clothCloth = w.clothCloth;
        callAt<void>(clothCloth->vtable->initializeMdt, clothCloth, n, w.clothAlloc);
    }

    // NORMAL n, WINDEFFECT w; FOLLOW x y z, K x y z, GRAVITY x y z: the cloth's floats.
    DC_FUNCTION(0x13fc60, "CommandNORMAL__FPPv", void, CommandNORMAL, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth.address) + 0x58) = *args[0];
    }
    DC_FUNCTION(0x13fc80, "CommandFOLLOW__FPPv", void, CommandFOLLOW, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth.address) + 0xd0) = *args[0];
        *Pointer<float>(get(world().clothCloth.address) + 0xd4) = *args[1];
        *Pointer<float>(get(world().clothCloth.address) + 0xd8) = *args[2];
    }
    DC_FUNCTION(0x13fcc0, "CommandK__FPPv", void, CommandK, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth.address) + 0xe0) = *args[0];
        *Pointer<float>(get(world().clothCloth.address) + 0xe4) = *args[1];
        *Pointer<float>(get(world().clothCloth.address) + 0xe8) = *args[2];
    }
    DC_FUNCTION(0x13fd00, "CommandWINDEFFECT__FPPv", void, CommandWINDEFFECT, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth.address) + 0x54) = *args[0];
    }
    DC_FUNCTION(0x13fd20, "CommandGRAVITY__FPPv", void, CommandGRAVITY, (Pointer<Pointer<float>> args))
    {
        *Pointer<float>(get(world().clothCloth.address) + 0xc0) = *args[0];
        *Pointer<float>(get(world().clothCloth.address) + 0xc4) = *args[1];
        *Pointer<float>(get(world().clothCloth.address) + 0xc8) = *args[2];
    }

    // POLYDIVE flags: up to 16 characters, each one other than '0' setting its column's flag (cloth + 0x7110 + 4i).
    DC_FUNCTION(0x13fd60, "CommandPOLYDIVE__FPPv", void, CommandPOLYDIVE, (int a0))
    {
        int i = *Pointer<uint32_t>(a0);
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            int n = int8_t(*Pointer<uint8_t>(i));
            if (!n)
                return;
            *Pointer<uint32_t>(int(AddressOf(world().clothCloth, gap6110[i2 * 4 + 4096]).address)) = (n ^ 48) != 0;
            i++;
        }
    }

    // BOUND frame m00 m01 m02 ... m32 radius: a collision bound (CBound(1, 1, 1), 0x130 bytes in the allocator) on the
    // named frame, its matrix from the 12 floats (rows at sp + 0x60, w 1 but the last 0; SetDir), its size the last
    // row's (+ 0x10..), the size's inverses where positive (+ 0x20..), its radius (+ 0x30); appended to the cloth's
    // bounds (the first at cloth + 0x44, each the previous's + 0). s2 args, s1 the bound, s0 the argument read.
    DC_FUNCTION(0x13fdb0, "CommandBOUND__FPPv", void, CommandBOUND, (int a0))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x90);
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
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 96) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + i * 4));
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 100) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + ((i + 1) << 2)));
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 104) = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + ((i + 2) << 2)));
            i += 3;
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 108) = kOne;
        }
        vector->w = 0.0f;
        CBound_SetDir3(operator_new2, frame2, vector2, vector3, vector, asFloat(values[0]), asFloat(values[1]));
        Float f2 = asFloat(values[2]);
        Float f3 = asFloat(values[1]);
        Float f4 = asFloat(values[0]);
        operator_new2->sizeX = f4;
        operator_new2->sizeY = f3;
        operator_new2->sizeZ = f2;
        if (operator_new2->sizeX > 0.0f)
            operator_new2->invSizeX = 1.0f / f4;
        if (operator_new2->sizeY > 0.0f)
            operator_new2->invSizeY = 1.0f / f3;
        if (operator_new2->sizeZ > 0.0f)
            operator_new2->invSizeZ = 1.0f / f2;
        operator_new2->word30 = *Pointer<uint32_t>(*Pointer<uint32_t>(a0 + i * 4));
        int clothBoundTail = w.clothBoundTail.address;
        if (clothBoundTail)
            *Pointer<uint32_t>(clothBoundTail) = operator_new2.address;
        else
            w.clothCloth->bounds = operator_new2;
        w.clothBoundTail = operator_new2;
    }

    // GetPackFileExt(unsigned int *, char *, unsigned int **, int, int *, char **): it calls GetPackFile, strcasecmp.
    DC_FUNCTION(0x13f870, "GetPackFileExt__FPUiPcPPUiiPiPPc", int, GetPackFileExt, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xb0> frame;
        Pointer<GetPackFileExtFrame> getPackFileExtFrame(frame + 0x0);
        int i = 0;
        int i2 = 0;
        do
        {
            int packFile3 = GetPackFile3(a0, i2, AddressOf(getPackFileExtFrame, name), AddressOf(getPackFileExtFrame, size));
            if (!packFile3)
                return i;
            int name2 = getPackFileExtFrame->name;
            for (;;)
            {
                int n = int8_t(*Pointer<uint8_t>(name2));
                if (!n)
                    break;
                loopTurned();
                if (int8_t(n) == 46)
                {
                    name2++;
                    break;
                }
                name2++;
            }
            if (!strcasecmp(a1, name2))
            {
                *Pointer<uint32_t>(a2 + i * 4) = packFile3;
                if (a5)
                    *Pointer<uint32_t>(a5 + i * 4) = getPackFileExtFrame->name;
                if (a4)
                    *Pointer<uint32_t>(a4 + i * 4) = getPackFileExtFrame->size;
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
        Pointer<ClothGetArgFrame> clothGetArgFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        if (!SkipSpace2(a0))
            return 0;
        int i = 0;
        int n;
        do
        {
            n = i;
            i++;
        } while (turn(int(*Pointer<uint32_t>(a1 + n * 4)) >= 0));
        for (int i2 = 0; turn(i2 < i - 1); i2++)
        {
            int i3 = 0;
            if (!SkipSpace2(a0))
                return 0;
            do
            {
                int pos3 = a0->pos;
                int n2 = *Pointer<uint8_t>(a0->text + pos3);
                a0->pos = pos3 + 1;
                int n3 = 1;
                if (a0->size < a0->pos)
                    n3 = 0;
                if (!n3)
                    return 0;
                if (n2 == 44 || !CheckChar2(int8_t(n2)))
                    break;
                Pointer<ClothGetArgFrame>(i3 + bytes.address)->token[0] = n2;
                i3++;
            } while (turn(true));
            Pointer<ClothGetArgFrame>(i3 + bytes.address)->token[0] = 0;
            int n2 = *Pointer<uint32_t>(a1 + i2 * 4);
            if (n2 != 2)
            {
                int i4 = 1;
                if (n2 != 1)
                {
                    if (n2)
                        return -1;
                    if (clothGetArgFrame->token[0] != 34)
                        return -1;
                    do
                    {
                        int token = clothGetArgFrame->token[i4];
                        if (token == 34)
                            break;
                        if (!token)
                            return -1;
                        i4++;
                    } while (turn(true));
                    clothGetArgFrame->token[i4] = 0;
                    strcpy(*Pointer<uint32_t>(a2 + i2 * 4), AddressOf(clothGetArgFrame, token[1]));
                }
                else
                {
                    int i5 = 0;
                    for (;;)
                    {
                        int token = Pointer<ClothGetArgFrame>(i5 + bytes.address)->token[0];
                        if (!token)
                            break;
                        loopTurned();
                        int n3 = int8_t(token);
                        if (n3 < 48 || n3 >= 58)
                            return -1;
                        i5++;
                    }
                    int atoi2 = atoi(AddressOf(clothGetArgFrame, token[0]));
                    *Pointer<uint32_t>(*Pointer<uint32_t>(a2 + i2 * 4)) = atoi2;
                }
            }
            else
            {
                int i4 = 0;
                for (;;)
                {
                    int token = Pointer<ClothGetArgFrame>(i4 + bytes.address)->token[0];
                    if (!token)
                        break;
                    loopTurned();
                    int n3 = int8_t(token);
                    if ((n3 < 48 || n3 >= 58) && n3 != 46 && n3 != 45)
                        return -1;
                    i4++;
                }
                Float dptofp2 = dptofp(atof(AddressOf(clothGetArgFrame, token[0])));
                *Pointer<uint32_t>(*Pointer<uint32_t>(a2 + i2 * 4)) = dptofp2.bits;
            }
        }
        return 1;
    }

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x140320, "SearchCommand__FR9input_strPi", int, SearchCommand2, (Pointer<InputText> a0, int a1))
    {
        Frame<0x150> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint8_t> bytes2(frame + 0x50);
        if (!SkipSpace2(a0))
            return 0;
        int i = 0;
        do
        {
            int pos3 = a0->pos;
            int n = *Pointer<uint8_t>(a0->text + pos3);
            a0->pos = pos3 + 1;
            int n2 = 1;
            if (a0->size < a0->pos)
                n2 = 0;
            if (!n2)
                return 0;
            if (!CheckChar2(int8_t(n)))
                break;
            Pointer<ClothSearchCommandFrame>(i + bytes.address)->word[0] = n;
            i++;
        } while (turn(true));
        Pointer<ClothSearchCommandFrame>(i + bytes.address)->word[0] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
            {
                *Pointer<uint32_t>(a1) = 10;
                return 1;
            }
            loopTurned();
            if (!strcmp(Command_2[i2 * 17], bytes2))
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
        int pos3;
        for (pos3 = a0->pos; turn(pos3 < a0->size); pos3++)
        {
            if (CheckChar2(int8_t(*Pointer<uint8_t>(text + pos3))))
                break;
        }
        a0->pos = pos3;
        if (pos3 >= a0->size)
            return 0;
        return 1;
    }
}
