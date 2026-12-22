// CRunScript: the script VM's value stack (methods at 0x23d980.. in SCUS_971.11) and the stack slots' helpers.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    // A value on the stack: its type, then an int, a float or the address of another slot.
    struct RS_STACKDATA
    {
        int32_t type; // 0 int, 1 float, 3 the address of a slot
        uint32_t value;
    };
    static_assert(sizeof(RS_STACKDATA) == 8);
    constexpr int32_t kInt = 0, kFloat = 1, kPointer = 3;

    struct CRunScript
    {
        uint8_t unknown00[0x10];
        uint32_t top;   // + 0x10: the next free slot (RS_STACKDATA *)
        uint32_t limit; // + 0x14: the end of the stack
    };
    static_assert(offsetof(CRunScript, top) == 0x10);

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        constexpr uint32_t kStackOverflow = 0x23d710, kCheckStack = 0x23d980;

        // void CRunScript::check_stack(): stkoverflow() (guest code) once the stack is full. this in a0.
        void checkStack(const Call &call, uint32_t from)
        {
            if (from == 0x23d9a4) // run on after the overflow's report
                return call.close(0x10, {{31, 0}});
            const CRunScript &script = *call.ptr<CRunScript>(0);
            call.open(0x10, {{31, 0}});
            call.leave(5, script.top);
            const uint64_t room = call.ctx->r[5].ud[0] < static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(script.limit)));
            call.leave64(3, room);
            if (!room && call.callGuest(8, kStackOverflow, 0x23d9a4))
                return;
            call.close(0x10, {{31, 0}});
        }

        // push_int, push_float, push_ptr after their check_stack: the type at the top, the top moved on, the value
        // (s0, or f20) in the slot. a0 the slot, v1 the new top.
        void pushTyped(const Call &call, uint32_t self, int32_t type, uint32_t value)
        {
            CRunScript &script = *Ptr<CRunScript>{call.ram, self};
            if (type != kInt)
                call.leave(4, static_cast<uint32_t>(type));
            const uint32_t slot = script.top;
            call.leave(3, slot);
            Ptr<RS_STACKDATA>{call.ram, slot}->type = type;
            call.leave(4, slot);
            script.top = slot + sizeof(RS_STACKDATA);
            call.leave(3, script.top);
            Ptr<RS_STACKDATA>{call.ram, slot}->value = value;
        }
    }

    DC_FUNCTION(0x23d980, "check_stack__10CRunScriptFv", void, CRunScript_check_stack, (int self))
    {
        uint32_t n = self;
        if (Pointer<CRunScript>(n)->top < Pointer<CRunScript>(n)->limit)
            return;
        stkoverflow();
    }

    // void CRunScript::push(RS_STACKDATA): the slot comes whole in a1 (64 bits: type, value), kept on the stack.
    DC_FUNCTION(0x23d9c0, "push__10CRunScriptF12RS_STACKDATA", void, CRunScript_push, (Pointer<CRunScript> self, uint64_t data))
    {
        CRunScript_check_stack(self);
        const Pointer<uint64_t> slot(self->top);
        self->top = slot.address + sizeof(RS_STACKDATA);
        *slot = data;
    }

    // void CRunScript::push_int(int), push_ptr(RS_STACKDATA *): this in s1, the value in s0 across check_stack.
    namespace
    {
        void pushWord(const Call &call, int32_t type, uint32_t site)
        {
            if (call.from != site)
            {
                call.open(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
                call.ctx->r[17] = call.ctx->r[4], call.ctx->r[16] = call.ctx->r[5];
                if (call.callSite(8, kCheckStack, site))
                    return;
                checkStack(call, 0);
                if (call.left())
                    return;
            }
            pushTyped(call, call.ctx->r[17].uw[0], type, call.ctx->r[16].uw[0]);
            call.close(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
        }
    }
    DC_FUNCTION(0x23da10, "push_int__10CRunScriptFi", void, CRunScript_push_int, (int self, int a1))
    {
        CRunScript_check_stack(self);
        uint32_t n = self;
        uint32_t top = Pointer<CRunScript>(n)->top;
        Pointer<RS_STACKDATA>(top)->type = kInt;
        Pointer<CRunScript>(n)->top = top + 8;
        Pointer<RS_STACKDATA>(top)->value = a1;
    }
    DC_FUNCTION(0x23dac0, "push_ptr__10CRunScriptFP12RS_STACKDATA", void, CRunScript_push_ptr, (int self, int a1))
    {
        CRunScript_check_stack(self);
        uint32_t n = self;
        uint32_t top = Pointer<CRunScript>(n)->top;
        Pointer<RS_STACKDATA>(top)->type = kPointer;
        Pointer<CRunScript>(n)->top = top + 8;
        Pointer<RS_STACKDATA>(top)->value = a1;
    }

    // void CRunScript::push_float(float): this in s0, the value in f20 (saved as a word) across check_stack.
    DC_FUNCTION(0x23db20, "push_float__10CRunScriptFf", void, CRunScript_push_float, (int self, Float a1))
    {
        CRunScript_check_stack(self);
        uint32_t n = self;
        uint32_t top = Pointer<CRunScript>(n)->top;
        Pointer<RS_STACKDATA>(top)->type = kFloat;
        Pointer<CRunScript>(n)->top = top + 8;
        Pointer<RS_STACKDATA>(top)->value = a1.bits;
    }

    // RS_STACKDATA CRunScript::pop(): the top slot, returned through a0 (this in a1); through a2, v1, f1, f0.
    DC_FUNCTION(0x23db80, "pop__10CRunScriptFv", void, CRunScript_pop, (Pointer<RS_STACKDATA> result, Pointer<CRunScript> self))
    {
        self->top -= sizeof(RS_STACKDATA);
        *result = *Pointer<RS_STACKDATA>(self->top);
    }

    // float GetStackFloat(RS_STACKDATA *): the value as a float (an int converted). v0: the type.
    DC_FUNCTION(0x1e1690, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat3, (int a0))
    {
        uint32_t n = a0;
        return Pointer<RS_STACKDATA>(n)->type == kInt ? Float(int(Pointer<RS_STACKDATA>(n)->value)) : asFloat(Pointer<RS_STACKDATA>(n)->value);
    }

    // void SetStack(RS_STACKDATA *, float): when the slot is a pointer, the slot it points to takes the float.
    DC_FUNCTION(0x1e16f0, "SetStack__FP12RS_STACKDATAf", void, SetStack6, (int a0, Float a1))
    {
        uint32_t n = a0;
        if (Pointer<RS_STACKDATA>(n)->type != kPointer)
            return;
        Pointer<RS_STACKDATA>(Pointer<RS_STACKDATA>(n)->value)->value = a1.bits;
    }

    // bool is_true(RS_STACKDATA v): v (64 bits in a0) stored at sp - 8 as the original's frame has it; its value
    // (v1) and type: true unless both 0.
    DC_FUNCTION(0x23d7b0, "is_true__F12RS_STACKDATA", int, is_true, (uint64_t v))
    {
        Frame<0x0> frame;
        *Pointer<uint64_t>(frame + -0x8) = v;
        return *Pointer<uint32_t>(frame + -0x8) || *Pointer<uint32_t>(frame + -0x4);
    }

    // int CRunScript::ext(RS_STACKDATA *args, int count): calls script extension args[0].value (a function of the
    // table at this + 4, this + 0 of them) with the rest of the arguments (args + 1, count - 1); an unknown number or
    // an empty slot prints an error (printf, guest code), a failed call another. s0 args.
    DC_FUNCTION(0x23dd00, "ext__10CRunScriptFP12RS_STACKDATAi", void, CRunScript_ext, (Pointer<decomp::CRunScript> self, Pointer<ScriptStackData> args, int count))
    {
        int value = args->value;
        if (value < 0 || value >= int(self->extCount))
        {
            printf(int(0x29f840), value, count);
            return;
        }
        int n = *Pointer<uint32_t>(self->extTable + (value << 2));
        if (!n)
        {
            printf(int(0x29f840), value, count);
            return;
        }
        if (callAt<int>(uint32_t(n), int(args.address + 8), int(count - 1), count))
            return;
        printf(int(0x29f860), int(args->value));
    }

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_FUNCTION(0x1e1640, "GetStackInt__FP12RS_STACKDATA", int, GetStackInt3, (Pointer<ScriptStackData> a0))
    {
        if (a0->type == 1)
            return fptosi(asFloat(a0->value));
        return a0->value;
    }

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x1e16c0, "GetStackString__FP12RS_STACKDATA", int, GetStackString3, (Pointer<ScriptStackData> a0))
    {
        return a0->value;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1e16d0, "SetStack__FP12RS_STACKDATAi", void, SetStack5, (Pointer<ScriptStackData> a0, int a1))
    {
        if (a0->type != 3)
            return;
        Pointer<ScriptStackData>(a0->value)->value = a1;
    }

    // print(RS_STACKDATA *, int): it calls printf, fptodp, fflush.
    DC_FUNCTION(0x23d850, "print__FP12RS_STACKDATAi", void, print2, (int a0, int a1))
    {
        Pointer<ScriptStackData> scriptStackData(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1)
                return;
            loopTurned();
            int type = scriptStackData->type;
            if (!type)
                printf(int(0x29f7f0), int(scriptStackData->value));
            else if (type == 2)
                printf(int(0x29f7f8), int(scriptStackData->value));
            else if (type == 1)
                printf(int(0x29f800), int(fptodp(asFloat(scriptStackData->value))));
            fflush(Pointer<Reent>(impurePtr().reent)->stdoutFile);
            i++;
            scriptStackData = Pointer<ScriptStackData>(scriptStackData.address + 8);
        }
    }

    // OpeningBookDraw(): it calls setbilinear, AllFadeForMenu, MenuTextureReload, CTextureManager::GetTexture,
    // DrawFullSizePicture, GetMenuCommonPutXY, ClsMes::Step, ClsMes::DrawMesWin and others.
    DC_FUNCTION(0x23d580, "OpeningBookDraw__Fv", void, OpeningBookDraw, ())
    {
        World &w = world();
        setbilinear(0);
        AllFadeForMenu(128);
        if (!w.openBook.shown)
            return;
        MenuTextureReload(w.openBook.textureBlock);
        DrawFullSizePicture(CTextureManager_GetTexture2(0x1c75870, 0x29f738, -1), 0, 0, 128);
        int step = w.openBook.step;
        if (uint32_t(step) >= 7)
            return;
        jumpTable();
        switch (step)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            MenuTextureReload(commonMenuMes2().fontTexture);
            commonMenuMes2().alpha = w.openBook.windowWord;
            GetMenuCommonPutXY(0x1da2350, 332 - commonMenuMes2().cellW);
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
            AllFadeForMenu(w.openBook.fade);
            return;
        default:
            NameEnterDraw();
            return;
        }
    }

    // runerror(const char *): it calls fprintf, exit.
    DC_FUNCTION(0x23d6c0, "runerror__FPCc", int, runerror, (int a0))
    {
        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f770), a0);
        return game_exit2(-1);
    }

    // stkoverflow(): it calls runerror.
    DC_FUNCTION(0x23d710, "stkoverflow__Fv", int, stkoverflow, ())
    {
        return runerror(0x29f788);
    }

    // chk_int(RS_STACKDATA, funcdata *): it calls fprintf, exit.
    DC_FUNCTION(0x23d740, "chk_int__F12RS_STACKDATAP8funcdata", int, chk_int, (uint64_t a0, Pointer<ScriptFunction> a1))
    {
        Frame<0x20> frame;
        Pointer<ScriptStackValue>(frame + 0x18)->packed = a0;
        int value = Member(ScriptStackData, value, frame + 0x1c);
        if (!Pointer<ScriptStackData>(frame + 0x18)->type)
            return value;
        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f7a0), int(a1->name));
        game_exit2(-1);
        return 0;
    }

    // divby0error(): it calls runerror.
    DC_FUNCTION(0x23d7f0, "divby0error__Fv", void, divby0error, ())
    {
        runerror(0x29f7d0);
    }

    // modby0error(): it calls runerror.
    DC_FUNCTION(0x23d820, "modby0error__Fv", void, modby0error, ())
    {
        runerror(0x29f7e0);
    }

    // CRunScript::push_str(char *): it calls CRunScript::check_stack.
    DC_FUNCTION(0x23da60, "push_str__10CRunScriptFPc", void, CRunScript_push_str, (Pointer<decomp::CRunScript> self, int a1))
    {
        CRunScript_check_stack(self);
        Pointer<ScriptStackData>(self->stackTop)->type = Float(Float::raw(0x2)).bits;
        Pointer<ScriptStackData> stackTop(self->stackTop);
        self->stackTop = stackTop.address + 8;
        stackTop->value = a1;
    }

    // CRunScript::call_func(funcdata *, vmcode_t *): it calls printf, exit, memset, CRunScript::check_stack.
    DC_FUNCTION(0x23dbb0, "call_func__10CRunScriptFP8funcdataP8vmcode_t", int, CRunScript_call_func, (Pointer<decomp::CRunScript> self, Pointer<ScriptFunction> a1, int a2))
    {
        if (self->callStackTop >= self->callStackLimit)
        {
            printf(int(0x29f810), int(a1.address), a2);
            game_exit2(-2);
        }
        Pointer<RsCallData>(self->callStackTop)->returnCode = a2;
        Pointer<RsCallData>(self->callStackTop)->func = self->curFunc;
        Pointer<RsCallData>(self->callStackTop)->frameBase = self->frameBase;
        self->frameBase = self->stackTop - (a1->argCount << 3);
        self->stackTop = self->frameBase + (a1->frameSlots << 3);
        self->curFunc = a1.address;
        self->callStackTop += 12;
        Pointer<ScriptFunction> curFunc(self->curFunc);
        int argCount = curFunc->argCount;
        memset(self->frameBase + (argCount << 3), 0, (curFunc->frameSlots - argCount) << 3);
        CRunScript_check_stack(self);
        return self->code + a1->codeOffset;
    }

    // CRunScript::ret_func(): a leaf (no calls).
    DC_FUNCTION(0x23dcc0, "ret_func__10CRunScriptFv", int, CRunScript_ret_func, (Pointer<decomp::CRunScript> self))
    {
        self->callStackTop -= 12;
        self->frameBase = Pointer<RsCallData>(self->callStackTop)->frameBase;
        self->curFunc = Pointer<RsCallData>(self->callStackTop)->func;
        return Pointer<RsCallData>(self->callStackTop)->returnCode;
    }

    // CRunScript::load(RS_PROG_HEADER *, RS_STACKDATA *, int, RS_CALLDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x23ddc0, "load__10CRunScriptFP14RS_PROG_HEADERP12RS_STACKDATAiP11RS_CALLDATAi", void, CRunScript_load, (Pointer<decomp::CRunScript> self, Pointer<ScriptProgramHeader> a1, int a2, int a3, int a4, int a5))
    {
        self->stackBase = a2;
        self->stackSize = a3;
        self->callStackBase = a4;
        self->callStackSize = a5;
        self->stackLimit = self->stackBase + (a3 << 3);
        self->callStackLimit = self->callStackBase + a5 * 12;
        self->program = a1.address;
        self->code = a1.address + a1->codeOffset;
    }

    // CRunScript::reload(RS_PROG_HEADER *): a leaf (no calls).
    DC_FUNCTION(0x23de10, "reload__10CRunScriptFP14RS_PROG_HEADER", void, CRunScript_reload, (Pointer<decomp::CRunScript> self, Pointer<ScriptProgramHeader> a1))
    {
        self->program = a1.address;
        self->code = a1.address + a1->codeOffset;
    }

    // CRunScript::ext_func(...): a leaf (no calls).
    DC_FUNCTION(0x23de30, "ext_func__10CRunScriptFPPFP12RS_STACKDATAi_ii", void, CRunScript_ext_func, (Pointer<decomp::CRunScript> self, int a1, int a2))
    {
        self->extTable = a1;
        self->extCount = a2;
    }

    // CRunScript::run(int): it calls printf, CRunScript::check_stack, memset, CRunScript::exe.
    DC_FUNCTION(0x23de70, "run__10CRunScriptFi", int, CRunScript_run, (Pointer<decomp::CRunScript> self, int a1))
    {
        Pointer<ScriptProgramHeader> program, program2;
        Pointer<ScriptFuncEntry> scriptFuncEntry;
        int i, argCount, n;
        Pointer<ScriptFunction> curFunc, curFunc2;
        if (!self->program)
            return -1;
        self->stackTop = self->stackBase;
        self->callStackTop = self->callStackBase;
        self->curFunc = 0;
        if (a1 < 0)
        {
            program = Pointer<ScriptProgramHeader>(self->program);
            self->curFunc = program.address + program->mainOffset;
        }
        else
        {
            program2 = Pointer<ScriptProgramHeader>(self->program);
            scriptFuncEntry = Pointer<ScriptFuncEntry>(program2.address + program2->funcTableOffset);
            i = 0;
            for (;;)
            {
                if (i >= int(program2->funcCount))
                    goto L1;
                loopTurned();
                if (scriptFuncEntry->id == a1)
                    break;
                i++;
                scriptFuncEntry = Pointer<ScriptFuncEntry>(scriptFuncEntry.address + 8);
            }
            self->curFunc = program2.address + scriptFuncEntry->offset;
        }
    L1:
        curFunc = Pointer<ScriptFunction>(self->curFunc);
        if (!curFunc)
        {
            printf(int(0x29f880), a1);
            return -1;
        }
        self->frameBase = self->stackTop - (curFunc->argCount << 3);
        self->stackTop = self->frameBase + (Pointer<ScriptFunction>(self->curFunc)->frameSlots << 3);
        CRunScript_check_stack(self);
        curFunc2 = Pointer<ScriptFunction>(self->curFunc);
        argCount = curFunc2->argCount;
        memset(self->frameBase + (argCount << 3), 0, (curFunc2->frameSlots - argCount) << 3);
        n = self->code + Pointer<ScriptFunction>(self->curFunc)->codeOffset;
        self->finished = 0;
        self->skipping = 0;
        CRunScript_exe(self, n);
        if (!self->finished)
            return 1;
        return 0;
    }
    DC_WAITS_FOR(0x23de70, kEdEventScript);

    // CRunScript::check_program(int): a leaf (no calls).
    DC_FUNCTION(0x23dff0, "check_program__10CRunScriptFi", int, CRunScript_check_program, (Pointer<decomp::CRunScript> self, int a1))
    {
        Pointer<ScriptProgramHeader> program(self->program);
        Pointer<ScriptFuncEntry> scriptFuncEntry(program.address + program->funcTableOffset);
        int i = 0;
        for (;;)
        {
            if (i >= int(program->funcCount))
                return 0;
            loopTurned();
            if (scriptFuncEntry->id == a1)
                return 1;
            i++;
            scriptFuncEntry = Pointer<ScriptFuncEntry>(scriptFuncEntry.address + 8);
        }
    }

    // CRunScript::skip(): it calls CRunScript::resume.
    DC_FUNCTION(0x23e050, "skip__10CRunScriptFv", void, CRunScript_skip, (Pointer<decomp::CRunScript> self))
    {
        self->skipping = 1;
        CRunScript_resume(self);
    }
    DC_WAITS_FOR(0x23e050, kEdEventScript);

    // CRunScript::exe(vmcode_t *): it calls CRunScript::push, CRunScript::pop, chk_int, CRunScript::push_ptr,
    // CRunScript::push_int, CRunScript::push_str, CRunScript::push_float, is_true and others.
    DC_FUNCTION(0x23e080, "exe__10CRunScriptFP8vmcode_t", void, CRunScript_exe, (Pointer<decomp::CRunScript> self, int a1))
    {
        Frame<0xf0> frame;
        Pointer<ScriptInstruction> pc;
        int opcode, operand2, n, n2, n3, n4, operand22, n5, n6, n7;
        int n8, operand, type, type2, type3, n9, type4, chk_int2, type5, type6;
        int type7, type8, value2, value3, n10, n11, n12, n13, n14, n15;
        int n16, n17, chk_int3, chk_int4, type9, type10;
        Pointer<ScriptStackData> scriptStackData, value;
        Float value4 = 0, value5 = 0;
        self->pc = a1;
        for (;;)
        {
            pc = Pointer<ScriptInstruction>(self->pc);
            opcode = pc->opcode;
            if (uint32_t(opcode) < 31)
            {
                jumpTable();
                switch (opcode)
                {
                case 0:
                case 22:
                    break;
                case 1:
                    operand2 = pc->operand2;
                    if (operand2 != 32)
                    {
                        if (operand2 != 16)
                        {
                            if (operand2 != 8)
                            {
                                if (operand2 != 4)
                                {
                                    if (operand2 != 2)
                                    {
                                        if (operand2 == 1)
                                            CRunScript_push(self, *Pointer<uint64_t>(self->frameBase + (pc->operand << 3)));
                                    }
                                    else
                                    {
                                        CRunScript_pop(frame + 0x68, self);
                                        n = chk_int(Pointer<ScriptStackValue>(frame + 0x68)->packed, self->curFunc) << 3;
                                        CRunScript_push(self, *Pointer<uint64_t>(self->frameBase + (Pointer<ScriptInstruction>(self->pc)->operand << 3) + n));
                                    }
                                }
                                else
                                {
                                    CRunScript_pop(frame + 0x70, self);
                                    n2 = chk_int(Pointer<ScriptStackValue>(frame + 0x70)->packed, self->curFunc) << 3;
                                    CRunScript_push(self, *Pointer<uint64_t>(Pointer<ScriptStackData>((Pointer<ScriptInstruction>(self->pc)->operand << 3) + self->frameBase)->value + n2));
                                }
                            }
                            else
                            {
                                *Pointer<uint32_t>(self->frameBase + (pc->operand << 3)) = 1;
                                CRunScript_push(self, *Pointer<uint64_t>(self->frameBase + (Pointer<ScriptInstruction>(self->pc)->operand << 3)));
                            }
                        }
                        else
                        {
                            CRunScript_pop(frame + 0x78, self);
                            n3 = chk_int(Pointer<ScriptStackValue>(frame + 0x78)->packed, self->curFunc) << 3;
                            *Pointer<uint32_t>(self->frameBase + (Pointer<ScriptInstruction>(self->pc)->operand << 3) + n3) = 1;
                            CRunScript_push(self, *Pointer<uint64_t>(self->frameBase + (Pointer<ScriptInstruction>(self->pc)->operand << 3) + n3));
                        }
                    }
                    else
                    {
                        CRunScript_pop(frame + 0x80, self);
                        n4 = chk_int(Pointer<ScriptStackValue>(frame + 0x80)->packed, self->curFunc) << 3;
                        *Pointer<uint32_t>(Pointer<ScriptStackData>((Pointer<ScriptInstruction>(self->pc)->operand << 3) + self->frameBase)->value + n4) = 1;
                        CRunScript_push(self, *Pointer<uint64_t>(Pointer<ScriptStackData>((Pointer<ScriptInstruction>(self->pc)->operand << 3) + self->frameBase)->value + n4));
                    }
                    break;
                case 2:
                    operand22 = pc->operand2;
                    if (operand22 != 32)
                    {
                        if (operand22 != 16)
                        {
                            if (operand22 != 8)
                            {
                                if (operand22 != 4)
                                {
                                    if (operand22 != 2)
                                    {
                                        if (operand22 == 1)
                                            CRunScript_push_ptr(self, self->frameBase + (pc->operand << 3));
                                    }
                                    else
                                    {
                                        CRunScript_pop(frame + 0x88, self);
                                        n5 = chk_int(Pointer<ScriptStackValue>(frame + 0x88)->packed, self->curFunc) << 3;
                                        CRunScript_push_ptr(self, self->frameBase + (Pointer<ScriptInstruction>(self->pc)->operand << 3) + n5);
                                    }
                                }
                                else
                                {
                                    CRunScript_pop(frame + 0x90, self);
                                    n6 = chk_int(Pointer<ScriptStackValue>(frame + 0x90)->packed, self->curFunc) << 3;
                                    CRunScript_push_ptr(self, Pointer<ScriptStackData>((Pointer<ScriptInstruction>(self->pc)->operand << 3) + self->frameBase)->value + n6);
                                }
                            }
                            else
                                CRunScript_push_ptr(self, self->frameBase + (pc->operand << 3));
                        }
                        else
                        {
                            CRunScript_pop(frame + 0x98, self);
                            n7 = chk_int(Pointer<ScriptStackValue>(frame + 0x98)->packed, self->curFunc) << 3;
                            CRunScript_push_ptr(self, self->frameBase + (Pointer<ScriptInstruction>(self->pc)->operand << 3) + n7);
                        }
                    }
                    else
                    {
                        CRunScript_pop(frame + 0xa0, self);
                        n8 = chk_int(Pointer<ScriptStackValue>(frame + 0xa0)->packed, self->curFunc) << 3;
                        CRunScript_push_ptr(self, Pointer<ScriptStackData>((Pointer<ScriptInstruction>(self->pc)->operand << 3) + self->frameBase)->value + n8);
                    }
                    break;
                case 3:
                    operand = pc->operand;
                    if (operand == 1)
                        CRunScript_push_int(self, pc->operand2);
                    else if (operand == 3)
                        CRunScript_push_str(self, self->code + pc->operand2);
                    else if (operand == 2)
                        CRunScript_push_float(self, asFloat(pc->operand2));
                    break;
                case 4:
                    self->stackTop -= 8;
                    break;
                case 5:
                    CRunScript_pop(frame + 0x50, self);
                    CRunScript_pop(frame + 0xa8, self);
                    scriptStackData = Pointer<ScriptStackData>(frame + 0x50);
                    value = Pointer<ScriptStackData>(Member(ScriptStackData, value, frame + 0xac));
                    value->type = scriptStackData->type;
                    value->value = scriptStackData->value;
                    CRunScript_push(self, Pointer<ScriptStackValue>(frame + 0x50)->packed);
                    break;
                case 6:
                    CRunScript_pop(frame + 0x58, self);
                    CRunScript_pop(frame + 0x60, self);
                    type = Pointer<ScriptStackData>(frame + 0x60)->type;
                    if (!type && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_int(self, Member(ScriptStackData, value, frame + 0x64) + Member(ScriptStackData, value, frame + 0x5c));
                    else if (type == 1 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) + asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else if (!type && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, Float(int(Member(ScriptStackData, value, frame + 0x64))) + asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else if (type == 1 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) + Float(int(Member(ScriptStackData, value, frame + 0x5c))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f8e0), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 7:
                    CRunScript_pop(frame + 0x58, self);
                    CRunScript_pop(frame + 0x60, self);
                    type2 = Pointer<ScriptStackData>(frame + 0x60)->type;
                    if (!type2 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_int(self, Member(ScriptStackData, value, frame + 0x64) - Member(ScriptStackData, value, frame + 0x5c));
                    else if (type2 == 1 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) - asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else if (!type2 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, Float(int(Member(ScriptStackData, value, frame + 0x64))) - asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else if (type2 == 1 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) - Float(int(Member(ScriptStackData, value, frame + 0x5c))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f920), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 8:
                    CRunScript_pop(frame + 0x58, self);
                    CRunScript_pop(frame + 0x60, self);
                    type3 = Pointer<ScriptStackData>(frame + 0x60)->type;
                    if (!type3 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_int(self, Member(ScriptStackData, value, frame + 0x64) * Member(ScriptStackData, value, frame + 0x5c));
                    else if (type3 == 1 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) * asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else if (!type3 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, Float(int(Member(ScriptStackData, value, frame + 0x64))) * asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else if (type3 == 1 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) * Float(int(Member(ScriptStackData, value, frame + 0x5c))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f960), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 9:
                    CRunScript_pop(frame + 0x58, self);
                    n9 = frame + 0x5c;
                    if (!Member(ScriptStackData, value, uint32_t(n9)))
                        divby0error();
                    CRunScript_pop(frame + 0x60, self);
                    type4 = Pointer<ScriptStackData>(frame + 0x60)->type;
                    if (!type4 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_int(self, int(Member(ScriptStackData, value, frame + 0x64)) / int(Member(ScriptStackData, value, uint32_t(n9))));
                    else if (type4 == 1 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) / asFloat(Member(ScriptStackData, value, uint32_t(n9))));
                    else if (!type4 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        CRunScript_push_float(self, Float(int(Member(ScriptStackData, value, frame + 0x64))) / asFloat(Member(ScriptStackData, value, uint32_t(n9))));
                    else if (type4 == 1 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x64)) / Float(int(Member(ScriptStackData, value, uint32_t(n9)))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f990), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 10:
                    CRunScript_pop(frame + 0xc0, self);
                    chk_int2 = chk_int(Pointer<ScriptStackValue>(frame + 0xc0)->packed, self->curFunc);
                    if (!chk_int2)
                        modby0error();
                    CRunScript_pop(frame + 0xc8, self);
                    CRunScript_push_int(self, chk_int(Pointer<ScriptStackValue>(frame + 0xc8)->packed, self->curFunc) % chk_int2);
                    break;
                case 11:
                    CRunScript_pop(frame + 0x58, self);
                    type5 = Pointer<ScriptStackData>(frame + 0x58)->type;
                    if (!type5)
                        CRunScript_push_int(self, 0 - Member(ScriptStackData, value, frame + 0x5c));
                    else if (type5 == 1)
                        CRunScript_push_float(self, -asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f9d0), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 12:
                    CRunScript_pop(frame + 0x58, self);
                    type6 = Pointer<ScriptStackData>(frame + 0x58)->type;
                    if (!type6)
                        CRunScript_push_float(self, Float(int(Member(ScriptStackData, value, frame + 0x5c))));
                    else if (type6 == 1)
                        CRunScript_push_float(self, asFloat(Member(ScriptStackData, value, frame + 0x5c)));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29fac0), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 13:
                    CRunScript_pop(frame + 0x58, self);
                    type7 = Pointer<ScriptStackData>(frame + 0x58)->type;
                    if (!type7)
                        CRunScript_push_int(self, Member(ScriptStackData, value, frame + 0x5c));
                    else if (type7 == 1)
                        CRunScript_push_int(self, fptosi(asFloat(Member(ScriptStackData, value, frame + 0x5c))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29fb00), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 14:
                    CRunScript_pop(frame + 0x58, self);
                    CRunScript_pop(frame + 0x60, self);
                    type8 = Pointer<ScriptStackData>(frame + 0x60)->type;
                    if (!type8 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                    {
                        value2 = Member(ScriptStackData, value, frame + 0x5c);
                        value3 = Member(ScriptStackData, value, frame + 0x64);
                        n10 = Pointer<ScriptInstruction>(self->pc)->operand - 40;
                        if (uint32_t(n10) < 6)
                        {
                            jumpTable();
                            switch (n10)
                            {
                            case 0:
                                CRunScript_push_int(self, uint32_t(value2 ^ value3) < 1);
                                break;
                            case 1:
                                CRunScript_push_int(self, (value2 ^ value3) != 0);
                                break;
                            case 2:
                                CRunScript_push_int(self, value3 < value2);
                                break;
                            case 3:
                                CRunScript_push_int(self, value2 < value3 ^ 1);
                                break;
                            case 4:
                                CRunScript_push_int(self, value2 < value3);
                                break;
                            default:
                                CRunScript_push_int(self, value3 < value2 ^ 1);
                                break;
                            }
                        }
                    }
                    else
                    {
                        if (type8 == 1 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        {
                            value4 = asFloat(Member(ScriptStackData, value, frame + 0x5c));
                            value5 = asFloat(Member(ScriptStackData, value, frame + 0x64));
                        }
                        else if (!type8 && Pointer<ScriptStackData>(frame + 0x58)->type == 1)
                        {
                            value4 = asFloat(Member(ScriptStackData, value, frame + 0x5c));
                            value5 = Float(int(Member(ScriptStackData, value, frame + 0x64)));
                        }
                        else if (type8 == 1 && !Pointer<ScriptStackData>(frame + 0x58)->type)
                        {
                            value4 = Float(int(Member(ScriptStackData, value, frame + 0x5c)));
                            value5 = asFloat(Member(ScriptStackData, value, frame + 0x64));
                        }
                        else
                        {
                            fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29f8a0), int(Pointer<ScriptFunction>(self->curFunc)->name));
                            game_exit2(-1);
                        }
                        n11 = Pointer<ScriptInstruction>(self->pc)->operand - 40;
                        if (uint32_t(n11) < 6)
                        {
                            jumpTable();
                            switch (n11)
                            {
                            case 0:
                                n12 = 1;
                                if (value4 != value5)
                                    n12 = 0;
                                CRunScript_push_int(self, n12 & 255);
                                break;
                            case 1:
                                n13 = 1;
                                if (value4 == value5)
                                    n13 = 0;
                                CRunScript_push_int(self, n13 & 255);
                                break;
                            case 2:
                                n14 = 1;
                                if (value5 >= value4)
                                    n14 = 0;
                                CRunScript_push_int(self, n14 & 255);
                                break;
                            case 3:
                                n15 = 1;
                                if (value5 > value4)
                                    n15 = 0;
                                CRunScript_push_int(self, n15 & 255);
                                break;
                            case 4:
                                n16 = 1;
                                if (value5 <= value4)
                                    n16 = 0;
                                CRunScript_push_int(self, n16 & 255);
                                break;
                            default:
                                n17 = 1;
                                if (value5 < value4)
                                    n17 = 0;
                                CRunScript_push_int(self, n17 & 255);
                                break;
                            }
                        }
                    }
                    break;
                case 15:
                    CRunScript_pop(frame + 0x50, self);
                    if (self->callStackTop == self->callStackBase)
                        goto L1;
                    self->stackTop = self->frameBase;
                    self->pc = CRunScript_ret_func(self);
                    CRunScript_push(self, Pointer<ScriptStackValue>(frame + 0x50)->packed);
                    break;
                case 16:
                    if (!self->skipping)
                    {
                        self->pc = self->code + pc->operand;
                        loopTurned();
                        continue;
                    }
                    break;
                case 17:
                    if (!self->skipping)
                    {
                        CRunScript_pop(frame + 0xb8, self);
                        if (!is_true(Pointer<ScriptStackValue>(frame + 0xb8)->packed))
                        {
                            if (Pointer<ScriptInstruction>(self->pc)->operand2)
                                CRunScript_push_int(self, 0);
                            self->pc = self->code + Pointer<ScriptInstruction>(self->pc)->operand;
                            loopTurned();
                            continue;
                        }
                    }
                    break;
                case 18:
                    if (!self->skipping)
                    {
                        CRunScript_pop(frame + 0xb0, self);
                        if (is_true(Pointer<ScriptStackValue>(frame + 0xb0)->packed))
                        {
                            if (Pointer<ScriptInstruction>(self->pc)->operand2)
                                CRunScript_push_int(self, 1);
                            self->pc = self->code + Pointer<ScriptInstruction>(self->pc)->operand;
                            loopTurned();
                            continue;
                        }
                    }
                    break;
                case 19:
                    self->pc = CRunScript_call_func(self, self->code + pc->operand2, pc);
                    self->pc -= 12;
                    break;
                case 20:
                    self->stackTop -= pc->operand << 3;
                    print2(self->stackTop, Pointer<ScriptInstruction>(self->pc)->operand);
                    break;
                case 21:
                    self->stackTop -= pc->operand << 3;
                    if (!self->skipping)
                        CRunScript_ext(self, self->stackTop, Pointer<ScriptInstruction>(self->pc)->operand);
                    break;
                case 23:
                    if (!self->skipping)
                    {
                        self->pc = pc.address + 12;
                        return;
                    }
                    break;
                case 24:
                    CRunScript_pop(frame + 0xd0, self);
                    chk_int3 = chk_int(Pointer<ScriptStackValue>(frame + 0xd0)->packed, self->curFunc);
                    CRunScript_pop(frame + 0xd8, self);
                    CRunScript_push_int(self, chk_int3 & chk_int(Pointer<ScriptStackValue>(frame + 0xd8)->packed, self->curFunc));
                    break;
                case 25:
                    CRunScript_pop(frame + 0xe0, self);
                    chk_int4 = chk_int(Pointer<ScriptStackValue>(frame + 0xe0)->packed, self->curFunc);
                    CRunScript_pop(frame + 0xe8, self);
                    CRunScript_push_int(self, chk_int4 | chk_int(Pointer<ScriptStackValue>(frame + 0xe8)->packed, self->curFunc));
                    break;
                case 26:
                    CRunScript_pop(frame + 0x58, self);
                    if (!Pointer<ScriptStackData>(frame + 0x58)->type)
                        CRunScript_push_int(self, (Member(ScriptStackData, value, frame + 0x5c) != 0 ^ 1) & 255);
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29fa90), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                case 27:
                    self->finished = 1;
                    self->pc = 0;
                    return;
                case 28:
                    if (self->skipping)
                    {
                        self->skipping = 0;
                        self->pc += 12;
                        return;
                    }
                    break;
                case 29:
                    CRunScript_pop(frame + 0x58, self);
                    type9 = Pointer<ScriptStackData>(frame + 0x58)->type;
                    if (!type9)
                        CRunScript_push_float(self, sinf(Float(int(Member(ScriptStackData, value, frame + 0x5c)))));
                    else if (type9 == 1)
                        CRunScript_push_float(self, sinf(asFloat(Member(ScriptStackData, value, frame + 0x5c))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29fa10), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                default:
                    CRunScript_pop(frame + 0x58, self);
                    type10 = Pointer<ScriptStackData>(frame + 0x58)->type;
                    if (!type10)
                        CRunScript_push_float(self, cosf(Float(int(Member(ScriptStackData, value, frame + 0x5c)))));
                    else if (type10 == 1)
                        CRunScript_push_float(self, cosf(asFloat(Member(ScriptStackData, value, frame + 0x5c))));
                    else
                    {
                        fprintf(int(Pointer<Reent>(impurePtr().reent)->stderrFile), int(0x29fa50), int(Pointer<ScriptFunction>(self->curFunc)->name));
                        game_exit2(-1);
                    }
                    break;
                }
            }
            self->pc += 12;
            loopTurned();
        }
    L1:
        self->result = Member(ScriptStackData, value, frame + 0x54);
        CRunScript_push(self, Pointer<ScriptStackValue>(frame + 0x50)->packed);
        self->pc = 0;
        self->finished = 1;
    }
    DC_WAITS_FOR(0x23e080, kEdEventScript);

    // CRunScript::resume(): it calls CRunScript::exe.
    DC_FUNCTION(0x23de40, "resume__10CRunScriptFv", void, CRunScript_resume, (Pointer<decomp::CRunScript> self))
    {
        int pc = self->pc;
        if (!pc)
            return;
        CRunScript_exe(self, pc);
    }
    DC_WAITS_FOR(0x23de40, kEdEventScript);

    // CRunScript::CRunScript(): a leaf (no calls).
    DC_FUNCTION(0x23d940, "__ct__10CRunScriptFv", int, CRunScript_construct, (Pointer<decomp::CRunScript> self))
    {
        self->stackTop = self->stackBase;
        self->stackLimit = self->stackBase;
        self->callStackTop = self->callStackBase;
        self->callStackLimit = self->callStackBase;
        self->pc = 0;
        self->extCount = 0;
        self->stackSize = 0;
        self->callStackSize = 0;
        self->skipping = 0;
        return self.address;
    }
}
