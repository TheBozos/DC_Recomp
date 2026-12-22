// CRunScript: the script VM's value stack (methods at 0x23d980.. in SCUS_971.11) and the stack slots' helpers.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    constexpr int32_t kInt = 0, kFloat = 1, kPointer = 3;

    DC_FUNCTION(0x23d980, "check_stack__10CRunScriptFv", void, CRunScript_check_stack, (Pointer<CRunScript> self))
    {
        if (self->stackTop.address < self->stackLimit)
            return;
        stkoverflow();
    }

    // void CRunScript::push(RS_STACKDATA): the slot comes whole in a1 (64 bits: type, value), kept on the stack.
    DC_FUNCTION(0x23d9c0, "push__10CRunScriptF12RS_STACKDATA", void, CRunScript_push, (Pointer<CRunScript> self, uint64_t data))
    {
        CRunScript_check_stack(self);
        const Pointer<uint64_t> slot(self->stackTop.address);
        self->stackTop = self->stackTop + 1;
        *slot = data;
    }

    // void CRunScript::push_int(int), push_ptr(RS_STACKDATA *): this in s1, the value in s0 across check_stack.
    DC_FUNCTION(0x23da10, "push_int__10CRunScriptFi", void, CRunScript_push_int, (Pointer<CRunScript> self, int operand))
    {
        CRunScript_check_stack(self);
        uint32_t stackTop = self->stackTop.address;
        Pointer<ScriptStackData>(stackTop)->type = kInt;
        self->stackTop = Pointer<ScriptStackData>(stackTop + 8);
        Pointer<ScriptStackData>(stackTop)->value = operand;
    }
    DC_FUNCTION(0x23dac0, "push_ptr__10CRunScriptFP12RS_STACKDATA", void, CRunScript_push_ptr, (Pointer<CRunScript> self, Pointer<ScriptStackData> scriptStackData))
    {
        CRunScript_check_stack(self);
        uint32_t stackTop = self->stackTop.address;
        Pointer<ScriptStackData>(stackTop)->type = kPointer;
        self->stackTop = Pointer<ScriptStackData>(stackTop + 8);
        Pointer<ScriptStackData>(stackTop)->value = scriptStackData.address;
    }

    // void CRunScript::push_float(float): this in s0, the value in f20 (saved as a word) across check_stack.
    DC_FUNCTION(0x23db20, "push_float__10CRunScriptFf", void, CRunScript_push_float, (Pointer<CRunScript> self, Float operand))
    {
        CRunScript_check_stack(self);
        uint32_t stackTop = self->stackTop.address;
        Pointer<ScriptStackData>(stackTop)->type = kFloat;
        self->stackTop = Pointer<ScriptStackData>(stackTop + 8);
        Pointer<ScriptStackData>(stackTop)->value = operand.bits;
    }

    // RS_STACKDATA CRunScript::pop(): the top slot, returned through a0 (this in a1); through a2, v1, f1, f0.
    DC_FUNCTION(0x23db80, "pop__10CRunScriptFv", void, CRunScript_pop, (Pointer<ScriptStackData> result, Pointer<CRunScript> self))
    {
        self->stackTop = self->stackTop - 1;
        *result = *self->stackTop;
    }

    // float GetStackFloat(RS_STACKDATA *): the value as a float (an int converted). v0: the type.
    DC_FUNCTION(0x1e1690, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat3, (Pointer<ScriptStackData> scriptStackData))
    {
        return scriptStackData->type == kInt ? Float(scriptStackData->value) : asFloat(scriptStackData->value);
    }

    // void SetStack(RS_STACKDATA *, float): when the slot is a pointer, the slot it points to takes the float.
    DC_FUNCTION(0x1e16f0, "SetStack__FP12RS_STACKDATAf", void, SetStack6, (Pointer<ScriptStackData> scriptStackData, Float a1))
    {
        if (scriptStackData->type != kPointer)
            return;
        Pointer<ScriptStackData>(scriptStackData->value)->value = a1.bits;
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
    DC_FUNCTION(0x23dd00, "ext__10CRunScriptFP12RS_STACKDATAi", void, CRunScript_ext, (Pointer<CRunScript> self, Pointer<ScriptStackData> args, int count2))
    {
        int value = args->value;
        if (value < 0 || value >= self->extCount)
        {
            printf(0x29f840 /* "not found ext %d\n" */, value, count2);
            return;
        }
        int extTable = self->extTable[value];
        if (!extTable)
        {
            printf(0x29f840 /* "not found ext %d\n" */, value, count2);
            return;
        }
        if (callAt<int>(uint32_t(extTable), args + 1, count2 - 1, count2))
            return;
        printf(0x29f860 /* "illegal function call ext %d\n" */, args->value);
    }

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_FUNCTION(0x1e1640, "GetStackInt__FP12RS_STACKDATA", int, GetStackInt3, (Pointer<ScriptStackData> scriptStackData))
    {
        if (scriptStackData->type == 1)
            return fptosi(asFloat(scriptStackData->value));
        return scriptStackData->value;
    }

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x1e16c0, "GetStackString__FP12RS_STACKDATA", int, GetStackString3, (Pointer<ScriptStackData> scriptStackData))
    {
        return scriptStackData->value;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1e16d0, "SetStack__FP12RS_STACKDATAi", void, SetStack5, (Pointer<ScriptStackData> args, int argCount))
    {
        if (args->type != 3)
            return;
        Pointer<ScriptStackData>(args->value)->value = argCount;
    }

    // print(RS_STACKDATA *, int): it calls printf, fptodp, fflush.
    DC_FUNCTION(0x23d850, "print__FP12RS_STACKDATAi", void, print2, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args;
        int i = 0;
        while (turn(i < argCount))
        {
            switch (int(arg->type))
            {
            case 0:
                printf(0x29f7f0 /* "%d" */, arg->value);
                break;
            case 1:
                printf(0x29f800 /* "%f" */, fptodp(asFloat(arg->value)));
                break;
            case 2:
                printf(0x29f7f8 /* "%s" */, arg->value);
                break;
            }
            fflush(impurePtr().reent->stdoutFile);
            i++;
            arg++;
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
        DrawFullSizePicture(CTextureManager_GetTexture2(TexManager, 0x29f738 /* "openbook" */, -1), 0, 0, 128);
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
            GetMenuCommonPutXY(CommonMenuMes2, 332 - commonMenuMes2().cellW);
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
            AllFadeForMenu(w.openBook.fade);
            return;
        default:
            NameEnterDraw();
            return;
        }
    }

    // runerror(const char *): it calls fprintf, exit.
    DC_FUNCTION(0x23d6c0, "runerror__FPCc", int, runerror, (Pointer<char> a0))
    {
        fprintf(impurePtr().reent->stderrFile, 0x29f770 /* "RUNTIME ERROR: %s\n" */, a0);
        return game_exit2(-1);
    }

    // stkoverflow(): it calls runerror.
    DC_FUNCTION(0x23d710, "stkoverflow__Fv", int, stkoverflow, ())
    {
        return runerror(0x29f788 /* "stack overflow" */);
    }

    // chk_int(RS_STACKDATA, funcdata *): it calls fprintf, exit.
    DC_FUNCTION(0x23d740, "chk_int__F12RS_STACKDATAP8funcdata", int, chk_int, (uint64_t packed, Pointer<ScriptFunction> scriptFunction))
    {
        Frame<0x20> frame;
        Pointer<ScriptStackData> scriptStackData(frame + 0x18);
        scriptStackData.as<ScriptStackValue>()->packed = packed;
        int value = scriptStackData->value;
        if (!scriptStackData->type)
            return value;
        fprintf(impurePtr().reent->stderrFile, 0x29f7a0 /* "RUNTIME ERROR: %s: operand is not integer\n" */, scriptFunction->name);
        game_exit2(-1);
        return 0;
    }

    // divby0error(): it calls runerror.
    DC_FUNCTION(0x23d7f0, "divby0error__Fv", void, divby0error, ())
    {
        runerror(0x29f7d0 /* "Divide by 0" */);
    }

    // modby0error(): it calls runerror.
    DC_FUNCTION(0x23d820, "modby0error__Fv", void, modby0error, ())
    {
        runerror(0x29f7e0 /* "Modulo by 0" */);
    }

    // CRunScript::push_str(char *): it calls CRunScript::check_stack.
    DC_FUNCTION(0x23da60, "push_str__10CRunScriptFPc", void, CRunScript_push_str, (Pointer<CRunScript> self, Pointer<char> a1))
    {
        CRunScript_check_stack(self);
        self->stackTop->type = Float(Float::raw(0x2)).bits;
        Pointer<ScriptStackData> stackTop = self->stackTop;
        self->stackTop = stackTop + 1;
        stackTop->value = a1.address;
    }

    // CRunScript::call_func(funcdata *, vmcode_t *): it calls printf, exit, memset, CRunScript::check_stack.
    DC_FUNCTION(0x23dbb0, "call_func__10CRunScriptFP8funcdataP8vmcode_t", int, CRunScript_call_func, (Pointer<CRunScript> self, Pointer<ScriptFunction> curFunc, int returnCode))
    {
        if (self->callStackTop.address >= self->callStackLimit)
        {
            printf(0x29f810, curFunc, returnCode);
            game_exit2(-2);
        }
        self->callStackTop->returnCode = returnCode;
        self->callStackTop->func = self->curFunc.address;
        self->callStackTop->frameBase = self->frameBase.address;
        self->frameBase = Pointer<ScriptStackData>(self->stackTop.address - (curFunc->argCount << 3));
        self->stackTop = self->frameBase + int(curFunc->frameSlots);
        self->curFunc = curFunc;
        self->callStackTop = self->callStackTop + 1;
        Pointer<ScriptFunction> curFunc2 = self->curFunc;
        int argCount = curFunc2->argCount;
        memset(self->frameBase + argCount, 0, (curFunc2->frameSlots - argCount) << 3);
        CRunScript_check_stack(self);
        return self->code + curFunc->codeOffset;
    }

    // CRunScript::ret_func(): a leaf (no calls).
    DC_FUNCTION(0x23dcc0, "ret_func__10CRunScriptFv", int, CRunScript_ret_func, (Pointer<CRunScript> self))
    {
        self->callStackTop = self->callStackTop - 1;
        self->frameBase = Pointer<ScriptStackData>(self->callStackTop->frameBase);
        self->curFunc = Pointer<ScriptFunction>(self->callStackTop->func);
        return self->callStackTop->returnCode;
    }

    // CRunScript::load(RS_PROG_HEADER *, RS_STACKDATA *, int, RS_CALLDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x23ddc0, "load__10CRunScriptFP14RS_PROG_HEADERP12RS_STACKDATAiP11RS_CALLDATAi", void, CRunScript_load, (Pointer<CRunScript> self, Pointer<ScriptProgramHeader> program, Pointer<ScriptStackData> stackBase, int stackSize, Pointer<RsCallData> callStackBase, int callStackSize))
    {
        self->stackBase = stackBase;
        self->stackSize = stackSize;
        self->callStackBase = callStackBase;
        self->callStackSize = callStackSize;
        self->stackLimit = int((self->stackBase + stackSize).address);
        self->callStackLimit = int((self->callStackBase + callStackSize).address);
        self->program = program;
        self->code = program.address + program->codeOffset;
    }

    // CRunScript::reload(RS_PROG_HEADER *): a leaf (no calls).
    DC_FUNCTION(0x23de10, "reload__10CRunScriptFP14RS_PROG_HEADER", void, CRunScript_reload, (Pointer<CRunScript> self, Pointer<ScriptProgramHeader> program))
    {
        self->program = program;
        self->code = program.address + program->codeOffset;
    }

    // CRunScript::ext_func(...): a leaf (no calls).
    DC_FUNCTION(0x23de30, "ext_func__10CRunScriptFPPFP12RS_STACKDATAi_ii", void, CRunScript_ext_func, (Pointer<CRunScript> self, int extTable, int extCount))
    {
        self->extTable = Pointer<int>(extTable);
        self->extCount = extCount;
    }

    // CRunScript::run(int): it calls printf, CRunScript::check_stack, memset, CRunScript::exe.
    DC_FUNCTION(0x23de70, "run__10CRunScriptFi", int, CRunScript_run, (Pointer<CRunScript> self, int id))
    {
        if (!self->program)
            return -1;
        self->stackTop = self->stackBase;
        self->callStackTop = self->callStackBase;
        self->curFunc = nullptr;
        if (id < 0)
        {
            Pointer<ScriptProgramHeader> program = self->program;
            self->curFunc = Pointer<ScriptFunction>(program.address + program->mainOffset);
        }
        else
        {
            Pointer<ScriptProgramHeader> program = self->program;
            Pointer<ScriptFuncEntry> scriptFuncEntry(program.address + program->funcTableOffset);
            int funcCount = 0;
            while (turn(funcCount < program->funcCount))
            {
                if (scriptFuncEntry->id == id)
                {
                    self->curFunc = Pointer<ScriptFunction>(program.address + scriptFuncEntry->offset);
                    break;
                }
                funcCount++;
                scriptFuncEntry++;
            }
        }
        Pointer<ScriptFunction> curFunc = self->curFunc;
        if (!curFunc)
        {
            printf(0x29f880 /* "not found program %d\n" */, id);
            return -1;
        }
        self->frameBase = Pointer<ScriptStackData>(self->stackTop.address - (curFunc->argCount << 3));
        self->stackTop = self->frameBase + int(self->curFunc->frameSlots);
        CRunScript_check_stack(self);
        Pointer<ScriptFunction> curFunc2 = self->curFunc;
        int argCount = curFunc2->argCount;
        memset(self->frameBase + argCount, 0, (curFunc2->frameSlots - argCount) << 3);
        int pc = self->code + self->curFunc->codeOffset;
        self->finished = 0;
        self->skipping = 0;
        CRunScript_exe(self, pc);
        if (!self->finished)
            return 1;
        return 0;
    }
    DC_WAITS_FOR(0x23de70, kEdEventScript);

    // CRunScript::check_program(int): a leaf (no calls).
    DC_FUNCTION(0x23dff0, "check_program__10CRunScriptFi", int, CRunScript_check_program, (Pointer<CRunScript> self, int id))
    {
        Pointer<ScriptProgramHeader> program = self->program;
        Pointer<ScriptFuncEntry> scriptFuncEntry(program.address + program->funcTableOffset);
        int funcCount = 0;
        while (turn(funcCount < program->funcCount))
        {
            if (scriptFuncEntry->id == id)
                return 1;
            funcCount++;
            scriptFuncEntry++;
        }
        return 0;
    }

    // CRunScript::skip(): it calls CRunScript::resume.
    DC_FUNCTION(0x23e050, "skip__10CRunScriptFv", void, CRunScript_skip, (Pointer<CRunScript> self))
    {
        self->skipping = 1;
        CRunScript_resume(self);
    }
    DC_WAITS_FOR(0x23e050, kEdEventScript);

    // CRunScript::exe(vmcode_t *): it calls CRunScript::push, CRunScript::pop, chk_int, CRunScript::push_ptr,
    // CRunScript::push_int, CRunScript::push_str, CRunScript::push_float, is_true and others.
    DC_FUNCTION(0x23e080, "exe__10CRunScriptFP8vmcode_t", void, CRunScript_exe, (Pointer<CRunScript> self, int pc))
    {
        Frame<0xf0> frame;
        Pointer<ScriptStackData> scriptStackData(frame + 0x50);
        Pointer<ScriptStackData> scriptStackData2(frame + 0x58);
        Pointer<ScriptStackData> scriptStackData3(frame + 0x60);
        Pointer<ScriptStackValue> scriptStackValue(frame + 0x68);
        Pointer<ScriptStackValue> scriptStackValue2(frame + 0x70);
        Pointer<ScriptStackValue> scriptStackValue3(frame + 0x78);
        Pointer<ScriptStackValue> scriptStackValue4(frame + 0x80);
        Pointer<ScriptStackValue> scriptStackValue5(frame + 0x88);
        Pointer<ScriptStackValue> scriptStackValue6(frame + 0x90);
        Pointer<ScriptStackValue> scriptStackValue7(frame + 0x98);
        Pointer<ScriptStackValue> scriptStackValue8(frame + 0xa0);
        Pointer<ScriptStackData> scriptStackData4(frame + 0xa8);
        Pointer<ScriptStackValue> scriptStackValue9(frame + 0xb0);
        Pointer<ScriptStackValue> scriptStackValue10(frame + 0xb8);
        Pointer<ScriptStackValue> scriptStackValue11(frame + 0xc0);
        Pointer<ScriptStackValue> scriptStackValue12(frame + 0xc8);
        Pointer<ScriptStackValue> scriptStackValue13(frame + 0xd0);
        Pointer<ScriptStackValue> scriptStackValue14(frame + 0xd8);
        Pointer<ScriptStackValue> scriptStackValue15(frame + 0xe0);
        Pointer<ScriptStackValue> scriptStackValue16(frame + 0xe8);
        self->pc = Pointer<ScriptInstruction>(pc);
        Float value = 0;
        Float value2 = 0;
        for (;;)
        {
            Pointer<ScriptInstruction> pc2 = self->pc;
            int opcode = pc2->opcode;
            if (uint32_t(opcode) < 31)
            {
                jumpTable();
                switch (opcode)
                {
                case 0:
                case 22:
                    break;
                case 1:
                    switch (int(pc2->operand2.bits))
                    {
                    case 1:
                        CRunScript_push(self, *Pointer<uint64_t>(int((self->frameBase + int(pc2->operand)).address)));
                        break;
                    case 2:
                    {
                        CRunScript_pop(scriptStackValue, self);
                        int n = chk_int(scriptStackValue->packed, self->curFunc) << 3;
                        CRunScript_push(self, *Pointer<uint64_t>(self->frameBase.address + (self->pc->operand << 3) + n));
                        break;
                    }
                    case 4:
                    {
                        CRunScript_pop(scriptStackValue2, self);
                        int n = chk_int(scriptStackValue2->packed, self->curFunc) << 3;
                        CRunScript_push(self, *Pointer<uint64_t>(self->frameBase[int(self->pc->operand)].value + n));
                        break;
                    }
                    case 8:
                        self->frameBase[int(pc2->operand)].type = Float(Float::raw(0x1)).bits;
                        CRunScript_push(self, *Pointer<uint64_t>(int((self->frameBase + int(self->pc->operand)).address)));
                        break;
                    case 16:
                    {
                        CRunScript_pop(scriptStackValue3, self);
                        int chk_int2 = chk_int(scriptStackValue3->packed, self->curFunc);
                        self->frameBase[self->pc->operand + chk_int2].type = Float(Float::raw(0x1)).bits;
                        CRunScript_push(self, *Pointer<uint64_t>(int((self->frameBase + (self->pc->operand + chk_int2)).address)));
                        break;
                    }
                    case 32:
                    {
                        CRunScript_pop(scriptStackValue4, self);
                        int chk_int2 = chk_int(scriptStackValue4->packed, self->curFunc);
                        *Pointer<uint32_t>(self->frameBase[int(self->pc->operand)].value + chk_int2 * 8) = 1;
                        CRunScript_push(self, *Pointer<uint64_t>(self->frameBase[int(self->pc->operand)].value + chk_int2 * 8));
                        break;
                    }
                    }
                    break;
                case 2:
                    switch (int(pc2->operand2.bits))
                    {
                    case 1:
                    case 8:
                        CRunScript_push_ptr(self, self->frameBase + int(pc2->operand));
                        break;
                    case 2:
                    {
                        CRunScript_pop(scriptStackValue5, self);
                        int n = chk_int(scriptStackValue5->packed, self->curFunc) << 3;
                        CRunScript_push_ptr(self, self->frameBase.address + (self->pc->operand << 3) + n);
                        break;
                    }
                    case 4:
                    {
                        CRunScript_pop(scriptStackValue6, self);
                        int n = chk_int(scriptStackValue6->packed, self->curFunc) << 3;
                        CRunScript_push_ptr(self, self->frameBase[int(self->pc->operand)].value + n);
                        break;
                    }
                    case 16:
                    {
                        CRunScript_pop(scriptStackValue7, self);
                        int n = chk_int(scriptStackValue7->packed, self->curFunc) << 3;
                        CRunScript_push_ptr(self, self->frameBase.address + (self->pc->operand << 3) + n);
                        break;
                    }
                    case 32:
                    {
                        CRunScript_pop(scriptStackValue8, self);
                        int n = chk_int(scriptStackValue8->packed, self->curFunc) << 3;
                        CRunScript_push_ptr(self, self->frameBase[int(self->pc->operand)].value + n);
                        break;
                    }
                    }
                    break;
                case 3:
                    switch (int(pc2->operand))
                    {
                    case 1:
                        CRunScript_push_int(self, pc2->operand2.bits);
                        break;
                    case 2:
                        CRunScript_push_float(self, pc2->operand2);
                        break;
                    case 3:
                        CRunScript_push_str(self, self->code + pc2->operand2.bits);
                        break;
                    }
                    break;
                case 4:
                    self->stackTop = self->stackTop - 1;
                    break;
                case 5:
                {
                    CRunScript_pop(scriptStackData, self);
                    CRunScript_pop(scriptStackData4, self);
                    Pointer<ScriptStackData> value3(scriptStackData4->value);
                    value3->type = scriptStackData->type;
                    value3->value = scriptStackData->value;
                    CRunScript_push(self, scriptStackData.as<ScriptStackValue>()->packed);
                    break;
                }
                case 6:
                {
                    CRunScript_pop(scriptStackData2, self);
                    CRunScript_pop(scriptStackData3, self);
                    int type = scriptStackData3->type;
                    if (!type && !scriptStackData2->type)
                        CRunScript_push_int(self, scriptStackData3->value + scriptStackData2->value);
                    else if (type == 1 && scriptStackData2->type == 1)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) + asFloat(scriptStackData2->value));
                    else if (!type && scriptStackData2->type == 1)
                        CRunScript_push_float(self, Float(scriptStackData3->value) + asFloat(scriptStackData2->value));
                    else if (type == 1 && !scriptStackData2->type)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) + Float(scriptStackData2->value));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29f8e0, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 7:
                {
                    CRunScript_pop(scriptStackData2, self);
                    CRunScript_pop(scriptStackData3, self);
                    int type = scriptStackData3->type;
                    if (!type && !scriptStackData2->type)
                        CRunScript_push_int(self, scriptStackData3->value - scriptStackData2->value);
                    else if (type == 1 && scriptStackData2->type == 1)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) - asFloat(scriptStackData2->value));
                    else if (!type && scriptStackData2->type == 1)
                        CRunScript_push_float(self, Float(scriptStackData3->value) - asFloat(scriptStackData2->value));
                    else if (type == 1 && !scriptStackData2->type)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) - Float(scriptStackData2->value));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29f920, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 8:
                {
                    CRunScript_pop(scriptStackData2, self);
                    CRunScript_pop(scriptStackData3, self);
                    int type = scriptStackData3->type;
                    if (!type && !scriptStackData2->type)
                        CRunScript_push_int(self, scriptStackData3->value * scriptStackData2->value);
                    else if (type == 1 && scriptStackData2->type == 1)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) * asFloat(scriptStackData2->value));
                    else if (!type && scriptStackData2->type == 1)
                        CRunScript_push_float(self, Float(scriptStackData3->value) * asFloat(scriptStackData2->value));
                    else if (type == 1 && !scriptStackData2->type)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) * Float(scriptStackData2->value));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29f960 /* "RUNTIME ERROR _MUL: %s: operand is not number\n" */, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 9:
                {
                    CRunScript_pop(scriptStackData2, self);
                    if (!scriptStackData2->value)
                        divby0error();
                    CRunScript_pop(scriptStackData3, self);
                    int type = scriptStackData3->type;
                    if (!type && !scriptStackData2->type)
                        CRunScript_push_int(self, scriptStackData3->value / scriptStackData2->value);
                    else if (type == 1 && scriptStackData2->type == 1)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) / asFloat(scriptStackData2->value));
                    else if (!type && scriptStackData2->type == 1)
                        CRunScript_push_float(self, Float(scriptStackData3->value) / asFloat(scriptStackData2->value));
                    else if (type == 1 && !scriptStackData2->type)
                        CRunScript_push_float(self, asFloat(scriptStackData3->value) / Float(scriptStackData2->value));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29f990, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 10:
                {
                    CRunScript_pop(scriptStackValue11, self);
                    int chk_int2 = chk_int(scriptStackValue11->packed, self->curFunc);
                    if (!chk_int2)
                        modby0error();
                    CRunScript_pop(scriptStackValue12, self);
                    CRunScript_push_int(self, chk_int(scriptStackValue12->packed, self->curFunc) % chk_int2);
                    break;
                }
                case 11:
                {
                    CRunScript_pop(scriptStackData2, self);
                    int type = scriptStackData2->type;
                    if (!type)
                        CRunScript_push_int(self, 0 - scriptStackData2->value);
                    else if (type == 1)
                        CRunScript_push_float(self, -asFloat(scriptStackData2->value));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29f9d0, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 12:
                {
                    CRunScript_pop(scriptStackData2, self);
                    int type = scriptStackData2->type;
                    if (!type)
                        CRunScript_push_float(self, Float(scriptStackData2->value));
                    else if (type == 1)
                        CRunScript_push_float(self, asFloat(scriptStackData2->value));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29fac0, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 13:
                {
                    CRunScript_pop(scriptStackData2, self);
                    int type = scriptStackData2->type;
                    if (!type)
                        CRunScript_push_int(self, scriptStackData2->value);
                    else if (type == 1)
                        CRunScript_push_int(self, fptosi(asFloat(scriptStackData2->value)));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29fb00, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                case 14:
                {
                    CRunScript_pop(scriptStackData2, self);
                    CRunScript_pop(scriptStackData3, self);
                    int type = scriptStackData3->type;
                    if (!type && !scriptStackData2->type)
                    {
                        int value3 = scriptStackData2->value;
                        int value4 = scriptStackData3->value;
                        int operand = self->pc->operand - 40;
                        if (uint32_t(operand) < 6)
                        {
                            jumpTable();
                            switch (operand)
                            {
                            case 0:
                                CRunScript_push_int(self, value3 == value4);
                                break;
                            case 1:
                                CRunScript_push_int(self, (value3 ^ value4) != 0);
                                break;
                            case 2:
                                CRunScript_push_int(self, value4 < value3);
                                break;
                            case 3:
                                CRunScript_push_int(self, value3 >= value4);
                                break;
                            case 4:
                                CRunScript_push_int(self, value3 < value4);
                                break;
                            default:
                                CRunScript_push_int(self, value4 >= value3);
                                break;
                            }
                        }
                    }
                    else
                    {
                        if (type == 1 && scriptStackData2->type == 1)
                        {
                            value = asFloat(scriptStackData2->value);
                            value2 = asFloat(scriptStackData3->value);
                        }
                        else if (!type && scriptStackData2->type == 1)
                        {
                            value = asFloat(scriptStackData2->value);
                            value2 = Float(scriptStackData3->value);
                        }
                        else if (type == 1 && !scriptStackData2->type)
                        {
                            value = Float(scriptStackData2->value);
                            value2 = asFloat(scriptStackData3->value);
                        }
                        else
                        {
                            fprintf(impurePtr().reent->stderrFile, 0x29f8a0, self->curFunc->name);
                            game_exit2(-1);
                        }
                        int operand = self->pc->operand - 40;
                        if (uint32_t(operand) < 6)
                        {
                            jumpTable();
                            switch (operand)
                            {
                            case 0:
                            {
                                int flag = 1;
                                if (value != value2)
                                    flag = 0;
                                CRunScript_push_int(self, flag & 255);
                                break;
                            }
                            case 1:
                            {
                                int flag = 1;
                                if (value == value2)
                                    flag = 0;
                                CRunScript_push_int(self, flag & 255);
                                break;
                            }
                            case 2:
                            {
                                int flag = 1;
                                if (value2 >= value)
                                    flag = 0;
                                CRunScript_push_int(self, flag & 255);
                                break;
                            }
                            case 3:
                            {
                                int flag = 1;
                                if (value2 > value)
                                    flag = 0;
                                CRunScript_push_int(self, flag & 255);
                                break;
                            }
                            case 4:
                            {
                                int flag = 1;
                                if (value2 <= value)
                                    flag = 0;
                                CRunScript_push_int(self, flag & 255);
                                break;
                            }
                            default:
                            {
                                int flag = 1;
                                if (value2 < value)
                                    flag = 0;
                                CRunScript_push_int(self, flag & 255);
                                break;
                            }
                            }
                        }
                    }
                    break;
                }
                case 15:
                    CRunScript_pop(scriptStackData, self);
                    if (self->callStackTop.address == self->callStackBase.address)
                    {
                        self->result = scriptStackData->value;
                        CRunScript_push(self, scriptStackData.as<ScriptStackValue>()->packed);
                        self->pc = nullptr;
                        self->finished = 1;
                        return;
                    }
                    self->stackTop = self->frameBase;
                    self->pc = Pointer<ScriptInstruction>(CRunScript_ret_func(self));
                    CRunScript_push(self, scriptStackData.as<ScriptStackValue>()->packed);
                    break;
                case 16:
                    if (!self->skipping)
                    {
                        self->pc = Pointer<ScriptInstruction>(self->code + pc2->operand);
                        loopTurned();
                        continue;
                    }
                    break;
                case 17:
                    if (!self->skipping)
                    {
                        CRunScript_pop(scriptStackValue10, self);
                        if (!is_true(scriptStackValue10->packed))
                        {
                            if (self->pc->operand2.bits)
                                CRunScript_push_int(self, 0);
                            self->pc = Pointer<ScriptInstruction>(self->code + self->pc->operand);
                            loopTurned();
                            continue;
                        }
                    }
                    break;
                case 18:
                    if (!self->skipping)
                    {
                        CRunScript_pop(scriptStackValue9, self);
                        if (is_true(scriptStackValue9->packed))
                        {
                            if (self->pc->operand2.bits)
                                CRunScript_push_int(self, 1);
                            self->pc = Pointer<ScriptInstruction>(self->code + self->pc->operand);
                            loopTurned();
                            continue;
                        }
                    }
                    break;
                case 19:
                    self->pc = Pointer<ScriptInstruction>(CRunScript_call_func(self, self->code + pc2->operand2.bits, pc2));
                    self->pc = self->pc - 1;
                    break;
                case 20:
                    self->stackTop = Pointer<ScriptStackData>(self->stackTop.address - (pc2->operand << 3));
                    print2(self->stackTop, self->pc->operand);
                    break;
                case 21:
                    self->stackTop = Pointer<ScriptStackData>(self->stackTop.address - (pc2->operand << 3));
                    if (!self->skipping)
                        CRunScript_ext(self, self->stackTop, self->pc->operand);
                    break;
                case 23:
                    if (!self->skipping)
                    {
                        self->pc = pc2 + 1;
                        return;
                    }
                    break;
                case 24:
                {
                    CRunScript_pop(scriptStackValue13, self);
                    int chk_int2 = chk_int(scriptStackValue13->packed, self->curFunc);
                    CRunScript_pop(scriptStackValue14, self);
                    CRunScript_push_int(self, chk_int2 & chk_int(scriptStackValue14->packed, self->curFunc));
                    break;
                }
                case 25:
                {
                    CRunScript_pop(scriptStackValue15, self);
                    int chk_int2 = chk_int(scriptStackValue15->packed, self->curFunc);
                    CRunScript_pop(scriptStackValue16, self);
                    CRunScript_push_int(self, chk_int2 | chk_int(scriptStackValue16->packed, self->curFunc));
                    break;
                }
                case 26:
                    CRunScript_pop(scriptStackData2, self);
                    if (!scriptStackData2->type)
                        CRunScript_push_int(self, !scriptStackData2->value);
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29fa90, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                case 27:
                    self->finished = 1;
                    self->pc = nullptr;
                    return;
                case 28:
                    if (self->skipping)
                    {
                        self->skipping = 0;
                        self->pc = self->pc + 1;
                        return;
                    }
                    break;
                case 29:
                {
                    CRunScript_pop(scriptStackData2, self);
                    int type = scriptStackData2->type;
                    if (!type)
                        CRunScript_push_float(self, sinf(Float(scriptStackData2->value)));
                    else if (type == 1)
                        CRunScript_push_float(self, sinf(asFloat(scriptStackData2->value)));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29fa10, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                default:
                {
                    CRunScript_pop(scriptStackData2, self);
                    int type = scriptStackData2->type;
                    if (!type)
                        CRunScript_push_float(self, cosf(Float(scriptStackData2->value)));
                    else if (type == 1)
                        CRunScript_push_float(self, cosf(asFloat(scriptStackData2->value)));
                    else
                    {
                        fprintf(impurePtr().reent->stderrFile, 0x29fa50, self->curFunc->name);
                        game_exit2(-1);
                    }
                    break;
                }
                }
            }
            self->pc = self->pc + 1;
            loopTurned();
        }
    }
    DC_WAITS_FOR(0x23e080, kEdEventScript);

    // CRunScript::resume(): it calls CRunScript::exe.
    DC_FUNCTION(0x23de40, "resume__10CRunScriptFv", void, CRunScript_resume, (Pointer<CRunScript> self))
    {
        Pointer<ScriptInstruction> pc = self->pc;
        if (!pc)
            return;
        CRunScript_exe(self, pc);
    }
    DC_WAITS_FOR(0x23de40, kEdEventScript);

    // CRunScript::CRunScript(): a leaf (no calls).
    DC_FUNCTION(0x23d940, "__ct__10CRunScriptFv", Pointer<CRunScript>, CRunScript_construct, (Pointer<CRunScript> self))
    {
        self->stackTop = self->stackBase;
        self->stackLimit = self->stackBase.address;
        self->callStackTop = self->callStackBase;
        self->callStackLimit = self->callStackBase.address;
        self->pc = nullptr;
        self->extCount = 0;
        self->stackSize = 0;
        self->callStackSize = 0;
        self->skipping = 0;
        return self;
    }
}
