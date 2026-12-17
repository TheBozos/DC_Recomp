// CRunScript: the script VM's value stack (methods at 0x23d980.. in SCUS_971.11) and the stack slots' helpers.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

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
        constexpr uint32_t kStackOverflow = 0x23d710, kCheckStack = 0x23d980;

        // void CRunScript::check_stack(): stkoverflow() (guest code) once the stack is full. this in a0.
        void checkStack(const Call &call)
        {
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

    DC_ROUTINE(0x23d980, "check_stack__10CRunScriptFv", calls, none) { checkStack(call); }

    // void CRunScript::push(RS_STACKDATA): the slot comes whole in a1 (64 bits: type, value), kept on the stack.
    DC_ROUTINE(0x23d9c0, "push__10CRunScriptF12RS_STACKDATA", calls, none)
    {
        const uint32_t self = call.arg(0);
        call.open(0x30, {{31, 0x10}, {16, 0}});
        call.ctx->r[16] = call.ctx->r[4];
        const uint32_t copy = call.sp() + 0x28;
        *Ptr<uint64_t>{call.ram, copy} = call.ctx->r[5].ud[0];
        if (call.callSite(8, kCheckStack, 0x23d9dc))
            return;
        checkStack(call);
        if (call.left())
            return;
        CRunScript &script = *Ptr<CRunScript>{call.ram, self};
        const uint32_t slot = script.top;
        call.leave(4, slot);
        script.top = slot + sizeof(RS_STACKDATA);
        call.leave(3, copy);
        const RS_STACKDATA data = *Ptr<RS_STACKDATA>{call.ram, copy};
        call.leaveFBits(1, static_cast<uint32_t>(data.type)), call.leaveFBits(0, data.value);
        *Ptr<RS_STACKDATA>{call.ram, slot} = data;
        call.close(0x30, {{31, 0x10}, {16, 0}});
    }

    // void CRunScript::push_int(int), push_ptr(RS_STACKDATA *): this in s1, the value in s0 across check_stack.
    namespace
    {
        void pushWord(const Call &call, int32_t type, uint32_t site)
        {
            call.open(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
            call.ctx->r[17] = call.ctx->r[4], call.ctx->r[16] = call.ctx->r[5];
            if (call.callSite(8, kCheckStack, site))
                return;
            checkStack(call);
            if (call.left())
                return;
            pushTyped(call, call.ctx->r[17].uw[0], type, call.ctx->r[16].uw[0]);
            call.close(0x30, {{31, 0x20}, {17, 0x10}, {16, 0}});
        }
    }
    DC_ROUTINE(0x23da10, "push_int__10CRunScriptFi", calls, none) { pushWord(call, kInt, 0x23da30); }
    DC_ROUTINE(0x23dac0, "push_ptr__10CRunScriptFP12RS_STACKDATA", calls, none) { pushWord(call, kPointer, 0x23dae0); }

    // void CRunScript::push_float(float): this in s0, the value in f20 (saved as a word) across check_stack.
    DC_ROUTINE(0x23db20, "push_float__10CRunScriptFf", calls, none)
    {
        call.open(0x30, {{31, 0x20}, {16, 0x10}});
        *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
        call.ctx->r[16] = call.ctx->r[4];
        call.ctx->fu[20] = call.ctx->fu[12];
        if (call.callSite(8, kCheckStack, 0x23db40))
            return;
        checkStack(call);
        if (call.left())
            return;
        pushTyped(call, call.ctx->r[16].uw[0], kFloat, call.ctx->fu[20]);
        call.close(0x30, {{31, 0x20}, {16, 0x10}});
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp() - 0x30};
    }

    // RS_STACKDATA CRunScript::pop(): the top slot, returned through a0 (this in a1); through a2, v1, f1, f0.
    DC_ROUTINE(0x23db80, "pop__10CRunScriptFv", leaf, none)
    {
        CRunScript &script = *Ptr<CRunScript>{call.ram, call.arg(1)};
        const uint32_t top = script.top;
        const RS_STACKDATA slot = *Ptr<RS_STACKDATA>{call.ram, top - sizeof(RS_STACKDATA)};
        script.top = top - sizeof(RS_STACKDATA);
        *Ptr<RS_STACKDATA>{call.ram, call.arg(0)} = slot;
        call.leave(6, top), call.leave(3, top - sizeof(RS_STACKDATA));
        call.leaveFBits(1, static_cast<uint32_t>(slot.type)), call.leaveFBits(0, slot.value);
    }

    // float GetStackFloat(RS_STACKDATA *): the value as a float (an int converted). v0: the type.
    DC_ROUTINE(0x1e1690, "GetStackFloat__FP12RS_STACKDATA", leaf, f0)
    {
        const RS_STACKDATA &slot = *call.ptr<RS_STACKDATA>(0);
        call.retFloat(slot.type == kInt ? ps2::fromInt(static_cast<int32_t>(slot.value)) : ps2::value(slot.value));
        call.leave(2, static_cast<uint32_t>(slot.type));
    }

    // void SetStack(RS_STACKDATA *, float): when the slot is a pointer, the slot it points to takes the float.
    DC_ROUTINE(0x1e16f0, "SetStack__FP12RS_STACKDATAf", leaf, none)
    {
        const RS_STACKDATA &slot = *call.ptr<RS_STACKDATA>(0);
        call.leave(5, static_cast<uint32_t>(slot.type));
        call.leave(3, kPointer);
        if (slot.type == kPointer)
        {
            Ptr<RS_STACKDATA>{call.ram, slot.value}->value = ps2::bits(call.farg(0));
            call.leave(3, slot.value);
        }
    }
}
