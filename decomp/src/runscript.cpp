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
        constexpr uint32_t kStackOverflow = 0x23d710; // void stkoverflow()

        // check_stack: stkoverflow() once the stack is full. `frame`: the stack used under the caller's sp when it is
        // called (stkoverflow's own frame goes under it).
        void checkStack(const Call &call, const CRunScript &script, uint32_t frame, uint32_t returnSite)
        {
            const bool room = static_cast<int32_t>(script.top) < static_cast<int32_t>(script.limit);
            call.leave(5, script.top);
            call.leave(3, room);
            if (!room)
                GuestCall(call, kStackOverflow, returnSite, 8).frame(frame + 0x10).run();
        }

        // push_*: a slot written at the top, the top moved on (after check_stack: 8 cycles).
        void push(const Call &call, int32_t type, uint32_t value, uint32_t frame, uint32_t checkReturn)
        {
            CRunScript &script = *call.ptr<CRunScript>(0);
            call.charge(8);
            checkStack(call, script, frame, checkReturn);
            const uint32_t slot = script.top;
            *Ptr<RS_STACKDATA>{call.ram, slot} = {type, value};
            script.top = slot + sizeof(RS_STACKDATA);
            call.leave(4, slot);
            call.leave(3, slot + sizeof(RS_STACKDATA));
        }
    }

    // void CRunScript::check_stack().
    DC_ROUTINE(0x23d980, "check_stack__10CRunScriptFv", calls, none)
    {
        checkStack(call, *call.ptr<CRunScript>(0), 0, 0x23d9a4);
    }

    // void CRunScript::push(RS_STACKDATA): the slot comes whole in a1 (64 bits: type, value).
    DC_ROUTINE(0x23d9c0, "push__10CRunScriptF12RS_STACKDATA", calls, none)
    {
        const uint64_t data = call.ctx->r[5].ud[0];
        const int32_t type = static_cast<int32_t>(data);
        const uint32_t value = static_cast<uint32_t>(data >> 32);
        push(call, type, value, 0x30, 0x23d9a4);
        // As the original leaves them: the slot copied from its stack copy (at sp - 8) through f1, f0.
        call.leave(3, call.sp() - 8);
        call.leaveFBits(1, static_cast<uint32_t>(type)), call.leaveFBits(0, value);
    }

    // void CRunScript::push_int(int), push_float(float), push_ptr(RS_STACKDATA *).
    DC_ROUTINE(0x23da10, "push_int__10CRunScriptFi", calls, none) { push(call, kInt, call.arg(1), 0x30, 0x23d9a4); }
    DC_ROUTINE(0x23db20, "push_float__10CRunScriptFf", calls, none)
    {
        push(call, kFloat, ps2::bits(call.farg(0)), 0x30, 0x23d9a4);
    }
    DC_ROUTINE(0x23dac0, "push_ptr__10CRunScriptFP12RS_STACKDATA", calls, none) { push(call, kPointer, call.arg(1), 0x30, 0x23d9a4); }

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
