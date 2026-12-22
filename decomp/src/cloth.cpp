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
    DC_FUNCTION(0x13f9c0, "InitCloth__FP9CFrameVu1R9input_strP14CDataAlloc2<1>", int, InitCloth, (Pointer<CFrameVu1> cframe, int in, Pointer<CDataAlloc2> alloc))
    {
        Frame<0x1080> frame;
        Pointer<InitClothFrame> initClothFrame(frame + 0x0);
        World &w = world();
        w.clothAlloc = alloc;
        Pointer<CCloth> operator_new2(operator_new(34128, CDataAlloc2_1_Alloc(alloc, 2134)));
        if (operator_new2)
            operator_new2 = CCloth_construct(operator_new2, 16, 16, 1.0f);
        w.clothCloth = operator_new2;
        w.clothFrame = cframe;
        w.clothBoundTail = nullptr;
        if (!cframe || !operator_new2)
            return 0;
        SkipSpace2(in);
        for (int arg = 0; turn(arg < 16); arg++)
            initClothFrame->args[arg] = int(AddressOf(initClothFrame, argBuffers[arg * 256]).address);
        while (turn(SearchCommand2(in, AddressOf(initClothFrame, command))))
        {
            int command = initClothFrame->command;
            if (command < 9 && command >= 0)
            {
                int arg = GetArg2(in, Command_2 + (command * 17 + 1), AddressOf(initClothFrame, args[0]));
                if (!arg)
                    break;
                if (arg < 0)
                    printf(0x2991e8 /* "error!!\n" */);
                callAt<void>(CommandExe_2[initClothFrame->command], frame + 0x1030);
            }
            else
                printf(0x2991d0 /* "unknown command!!\n" */);
        }
        return w.clothCloth.address;
    }

    // SIZE w h: the cloth's columns and rows (+ 0x2C, + 0x30), each held to 1..16.
    DC_FUNCTION(0x13fb80, "CommandSIZE__FPPv", void, CommandSIZE, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        int rows = **args;
        int columns = *args[1];
        if (rows <= 0)
            rows = 1;
        if (rows >= 17)
            rows = 16;
        if (columns <= 0)
            columns = 1;
        if (columns >= 17)
            columns = 16;
        w.clothCloth->rows = rows;
        w.clothCloth->columns = columns;
    }

    // FRAME name: the frame the cloth follows (the hung-from frame's SearchFrame, at cloth + 0x3C); when found, its
    // + 0xB0 set to 2 and the cloth's mesh made from the frame's visual (cloth->vtable[+0x24](visual->vtable[+0x10]
    // (), alloc)).
    DC_FUNCTION(0x13fbe0, "CommandFRAME__FPPv", void, CommandFRAME, (Pointer<Pointer<int>> args))
    {
        World &w = world();
        Pointer<CFrameVu1> frame2 = CFrame_SearchFrame(w.clothFrame, *args).as<CFrameVu1>();
        w.clothCloth->anchorFrame = frame2.as<CFrame>();
        if (!frame2)
            return;
        frame2->frame.attr.drawFlags = 2;
        Pointer<CVisualVu1> visual = CFrameVu1_GetVisual(frame2);
        Pointer<MdtHeader> mDTDataAddress(visual->vtable->getMDTDataAddress(visual));
        Pointer<CCloth> clothCloth = w.clothCloth;
        clothCloth->vtable->initializeMdt(clothCloth, mDTDataAddress, w.clothAlloc);
    }

    // NORMAL n, WINDEFFECT w; FOLLOW x y z, K x y z, GRAVITY x y z: the cloth's floats.
    DC_FUNCTION(0x13fc60, "CommandNORMAL__FPPv", void, CommandNORMAL, (Pointer<Pointer<Float>> args))
    {
        *Pointer<Float>(get(world().clothCloth.address) + 0x58) = *args[0];
    }
    DC_FUNCTION(0x13fc80, "CommandFOLLOW__FPPv", void, CommandFOLLOW, (Pointer<Pointer<Float>> args))
    {
        *Pointer<Float>(get(world().clothCloth.address) + 0xd0) = *args[0];
        *Pointer<Float>(get(world().clothCloth.address) + 0xd4) = *args[1];
        *Pointer<Float>(get(world().clothCloth.address) + 0xd8) = *args[2];
    }
    DC_FUNCTION(0x13fcc0, "CommandK__FPPv", void, CommandK, (Pointer<Pointer<Float>> args))
    {
        *Pointer<Float>(get(world().clothCloth.address) + 0xe0) = *args[0];
        *Pointer<Float>(get(world().clothCloth.address) + 0xe4) = *args[1];
        *Pointer<Float>(get(world().clothCloth.address) + 0xe8) = *args[2];
    }
    DC_FUNCTION(0x13fd00, "CommandWINDEFFECT__FPPv", void, CommandWINDEFFECT, (Pointer<Pointer<Float>> args))
    {
        *Pointer<Float>(get(world().clothCloth.address) + 0x54) = *args[0];
    }
    DC_FUNCTION(0x13fd20, "CommandGRAVITY__FPPv", void, CommandGRAVITY, (Pointer<Pointer<Float>> args))
    {
        *Pointer<Float>(get(world().clothCloth.address) + 0xc0) = *args[0];
        *Pointer<Float>(get(world().clothCloth.address) + 0xc4) = *args[1];
        *Pointer<Float>(get(world().clothCloth.address) + 0xc8) = *args[2];
    }

    // POLYDIVE flags: up to 16 characters, each one other than '0' setting its column's flag (cloth + 0x7110 + 4i).
    DC_FUNCTION(0x13fd60, "CommandPOLYDIVE__FPPv", void, CommandPOLYDIVE, (Pointer<Pointer<int>> args))
    {
        Pointer<uint8_t> bytes = args->as<uint8_t>();
        for (int i = 0; turn(i < 16); i++)
        {
            int n = int8_t(*bytes);
            if (!n)
                return;
            *AddressOf(world().clothCloth, gap6110[i * 4 + 4096]).as<uint32_t>() = (n ^ 48) != 0;
            bytes++;
        }
    }

    // BOUND frame m00 m01 m02 ... m32 radius: a collision bound (CBound(1, 1, 1), 0x130 bytes in the allocator) on the
    // named frame, its matrix from the 12 floats (rows at sp + 0x60, w 1 but the last 0; SetDir), its size the last
    // row's (+ 0x10..), the size's inverses where positive (+ 0x20..), its radius (+ 0x30); appended to the cloth's
    // bounds (the first at cloth + 0x44, each the previous's + 0). s2 args, s1 the bound, s0 the argument read.
    DC_FUNCTION(0x13fdb0, "CommandBOUND__FPPv", void, CommandBOUND, (Pointer<Pointer<int>> args))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x90);
        World &w = world();
        Pointer<CBound> operator_new2(operator_new(304, CDataAlloc2_1_Alloc(w.clothAlloc, 20)));
        if (operator_new2)
            operator_new2 = CBound_construct(operator_new2, 1.0f, 1.0f, 1.0f);
        if (!operator_new2)
            return;
        int i = 1;
        Pointer<CFrame> frame2 = CFrame_SearchFrame(w.clothFrame, *args);
        if (!frame2)
            return;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            *(vector + i2).as<uint32_t>() = *args[i];
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 100) = *args[i + 1];
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 104) = *args[i + 2];
            i += 3;
            *Pointer<uint32_t>(i2 * 16 + (frame + 0) + 108) = kOne;
        }
        vector->w = 0.0f;
        CBound_SetDir3(operator_new2, frame2, vector2, vector3, vector, asFloat(values[0]), asFloat(values[1]));
        Float sizeZ = asFloat(values[2]);
        Float sizeY = asFloat(values[1]);
        Float sizeX = asFloat(values[0]);
        operator_new2->sizeX = sizeX;
        operator_new2->sizeY = sizeY;
        operator_new2->sizeZ = sizeZ;
        if (operator_new2->sizeX > 0.0f)
            operator_new2->invSizeX = 1.0f / sizeX;
        if (operator_new2->sizeY > 0.0f)
            operator_new2->invSizeY = 1.0f / sizeY;
        if (operator_new2->sizeZ > 0.0f)
            operator_new2->invSizeZ = 1.0f / sizeZ;
        operator_new2->word30 = *args[i];
        Pointer<CBound> clothBoundTail = w.clothBoundTail;
        if (clothBoundTail)
            clothBoundTail->word00 = operator_new2;
        else
            w.clothCloth->bounds = operator_new2;
        w.clothBoundTail = operator_new2;
    }

    // GetPackFileExt(unsigned int *, char *, unsigned int **, int, int *, char **): it calls GetPackFile, strcasecmp.
    DC_FUNCTION(0x13f870, "GetPackFileExt__FPUiPcPPUiiPiPPc", int, GetPackFileExt, (Pointer<int> a0, Pointer<char> a1, Pointer<int> out, int a3, Pointer<int> out2, Pointer<int> out3))
    {
        Frame<0xb0> frame;
        Pointer<GetPackFileExtFrame> getPackFileExtFrame(frame + 0x0);
        int i = 0;
        int i2 = 0;
        do
        {
            int packFile = GetPackFile3(a0, i2, AddressOf(getPackFileExtFrame, name), AddressOf(getPackFileExtFrame, size));
            if (!packFile)
                return i;
            Pointer<uint8_t> name = getPackFileExtFrame->name;
            for (;;)
            {
                int n = int8_t(*name);
                if (!n)
                    break;
                loopTurned();
                if (int8_t(n) == 46)
                {
                    name++;
                    break;
                }
                name++;
            }
            if (!strcasecmp(a1, name))
            {
                out[i] = packFile;
                if (out3)
                    out3[i] = getPackFileExtFrame->name.address;
                if (out2)
                    out2[i] = getPackFileExtFrame->size;
                i++;
                if (i >= a3)
                    return i;
            }
            i2++;
        } while (turn(true));
    }

    // GetArg(input_str &, int *, void **): it calls SkipSpace, CheckChar, strcpy, atoi, atof, dptofp.
    DC_FUNCTION(0x140000, "GetArg__FR9input_strPiPPv", int, GetArg2, (Pointer<InputText> inputText, Pointer<int> a1, Pointer<Pointer<int>> args))
    {
        Frame<0x180> frame;
        Pointer<ClothGetArgFrame> clothGetArgFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        if (!SkipSpace2(inputText))
            return 0;
        int i = 0;
        int n;
        do
        {
            n = i;
            i++;
        } while (turn(a1[n] >= 0));
        for (int i2 = 0; turn(i2 < i - 1); i2++)
        {
            int i3 = 0;
            if (!SkipSpace2(inputText))
                return 0;
            do
            {
                int pos = inputText->pos;
                int token = *Pointer<uint8_t>(inputText->text + pos);
                inputText->pos = pos + 1;
                if (inputText->size < inputText->pos)
                    return 0;
                if (token == 44 || !CheckChar2(int8_t(token)))
                    break;
                Pointer<ClothGetArgFrame>(i3 + bytes.address)->token[0] = token;
                i3++;
            } while (turn(true));
            Pointer<ClothGetArgFrame>(i3 + bytes.address)->token[0] = 0;
            int n2 = a1[i2];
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
                    strcpy(args[i2], AddressOf(clothGetArgFrame, token[1]));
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
                    int n3 = atoi(AddressOf(clothGetArgFrame, token[0]));
                    *args[i2] = n3;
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
                *args[i2] = dptofp2.bits;
            }
        }
        return 1;
    }

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_FUNCTION(0x140320, "SearchCommand__FR9input_strPi", int, SearchCommand2, (Pointer<InputText> inputText, Pointer<int> out))
    {
        Frame<0x150> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint8_t> bytes2(frame + 0x50);
        if (!SkipSpace2(inputText))
            return 0;
        int i = 0;
        do
        {
            int pos = inputText->pos;
            int token = *Pointer<uint8_t>(inputText->text + pos);
            inputText->pos = pos + 1;
            if (inputText->size < inputText->pos)
                return 0;
            if (!CheckChar2(int8_t(token)))
                break;
            Pointer<ClothSearchCommandFrame>(i + bytes.address)->word[0] = token;
            i++;
        } while (turn(true));
        Pointer<ClothSearchCommandFrame>(i + bytes.address)->word[0] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 9)
            {
                *out = 10;
                return 1;
            }
            loopTurned();
            if (!strcmp(Command_2[i2 * 17], bytes2))
            {
                *out = i2;
                return 1;
            }
            i2++;
        }
    }

    // SkipSpace(input_str &): it calls CheckChar.
    DC_FUNCTION(0x140470, "SkipSpace__FR9input_str", int, SkipSpace2, (Pointer<InputText> inputText))
    {
        int text = inputText->text;
        int pos;
        for (pos = inputText->pos; turn(pos < inputText->size); pos++)
        {
            if (CheckChar2(int8_t(*Pointer<uint8_t>(text + pos))))
                break;
        }
        inputText->pos = pos;
        if (pos >= inputText->size)
            return 0;
        return 1;
    }
}
