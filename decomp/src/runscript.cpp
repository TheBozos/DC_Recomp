// CRunScript: the script VM's value stack (methods at 0x23d980.. in SCUS_971.11) and the stack slots' helpers.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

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

    DC_ROUTINE(0x23d980, "check_stack__10CRunScriptFv", calls, none) { checkStack(call, call.from); }
    DC_RESUMES(0x23d980, 0x23d9a4);

    // void CRunScript::push(RS_STACKDATA): the slot comes whole in a1 (64 bits: type, value), kept on the stack.
    DC_ROUTINE(0x23d9c0, "push__10CRunScriptF12RS_STACKDATA", calls, none)
    {
        if (call.from != 0x23d9dc)
        {
            call.open(0x30, {{31, 0x10}, {16, 0}});
            call.ctx->r[16] = call.ctx->r[4];
            *Ptr<uint64_t>{call.ram, call.sp() + 0x28} = call.ctx->r[5].ud[0];
            if (call.callSite(8, kCheckStack, 0x23d9dc))
                return;
            checkStack(call, 0);
            if (call.left())
                return;
        }
        const uint32_t copy = call.sp() + 0x28;
        CRunScript &script = *Ptr<CRunScript>{call.ram, call.ctx->r[16].uw[0]};
        const uint32_t slot = script.top;
        call.leave(4, slot);
        script.top = slot + sizeof(RS_STACKDATA);
        call.leave(3, copy);
        const RS_STACKDATA data = *Ptr<RS_STACKDATA>{call.ram, copy};
        call.leaveFBits(1, static_cast<uint32_t>(data.type)), call.leaveFBits(0, data.value);
        *Ptr<RS_STACKDATA>{call.ram, slot} = data;
        call.close(0x30, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x23d9c0, 0x23d9dc);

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
    DC_ROUTINE(0x23da10, "push_int__10CRunScriptFi", calls, none) { pushWord(call, kInt, 0x23da30); }
    DC_RESUMES(0x23da10, 0x23da30);
    DC_ROUTINE(0x23dac0, "push_ptr__10CRunScriptFP12RS_STACKDATA", calls, none) { pushWord(call, kPointer, 0x23dae0); }
    DC_RESUMES(0x23dac0, 0x23dae0);

    // void CRunScript::push_float(float): this in s0, the value in f20 (saved as a word) across check_stack.
    DC_ROUTINE(0x23db20, "push_float__10CRunScriptFf", calls, none)
    {
        if (call.from != 0x23db40)
        {
            call.open(0x30, {{31, 0x20}, {16, 0x10}});
            *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
            call.ctx->r[16] = call.ctx->r[4];
            call.ctx->fu[20] = call.ctx->fu[12];
            if (call.callSite(8, kCheckStack, 0x23db40))
                return;
            checkStack(call, 0);
            if (call.left())
                return;
        }
        pushTyped(call, call.ctx->r[16].uw[0], kFloat, call.ctx->fu[20]);
        call.close(0x30, {{31, 0x20}, {16, 0x10}});
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp() - 0x30};
    }
    DC_RESUMES(0x23db20, 0x23db40);

    // RS_STACKDATA CRunScript::pop(): the top slot, returned through a0 (this in a1); through a2, v1, f1, f0.
    DC_ROUTINE(0x23db80, "pop__10CRunScriptFv", leaf, none)
    {
        CRunScript &script = *Ptr<CRunScript>{call.ram, call.arg(1)};
        const uint32_t top = script.top;
        const RS_STACKDATA slot = *Ptr<RS_STACKDATA>{call.ram, top - static_cast<uint32_t>(sizeof(RS_STACKDATA))};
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

    // bool is_true(RS_STACKDATA v): v (64 bits in a0) stored at sp - 8 as the original's frame has it; its value
    // (v1) and type: true unless both 0.
    DC_ROUTINE(0x23d7b0, "is_true__F12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        const uint32_t slot = call.sp() - 0x10 + 8;
        *Ptr<uint64_t>{call.ram, slot} = r[4].ud[0];
        const uint32_t type = *Ptr<uint32_t>{call.ram, slot}, value = *Ptr<uint32_t>{call.ram, slot + 4};
        call.leave(3, value);
        r[2].ud[0] = (type == 0 && value == 0) ? 0 : 1;
    }

    // int CRunScript::ext(RS_STACKDATA *args, int count): calls script extension args[0].value (a function of the
    // table at this + 4, this + 0 of them) with the rest of the arguments (args + 1, count - 1); an unknown number or
    // an empty slot prints an error (printf, guest code), a failed call another. s0 args.
    DC_ROUTINE(0x23dd00, "ext__10CRunScriptFP12RS_STACKDATAi", calls, none)
    {
        auto &r = call.ctx->r;
        auto sxw = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
        switch (call.from)
        {
        case 0x23dd3c:
        case 0x23dd6c:
        case 0x23dda0: goto done;
        case 0x23dd84: goto called;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[16] = r[5];
        r[5].ud[0] = sxw(*Ptr<uint32_t>{call.ram, r[5].uw[0] + 4});
        if (static_cast<int64_t>(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sxw(*Ptr<uint32_t>{call.ram, r[4].uw[0]});
            r[2].ud[0] = static_cast<int64_t>(r[5].ud[0]) < static_cast<int64_t>(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sxw(r[5].uw[0] << 2);
                r[2].ud[0] = sxw(*Ptr<uint32_t>{call.ram, r[4].uw[0] + 4});
                r[2].ud[0] = sxw(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sxw(*Ptr<uint32_t>{call.ram, r[2].uw[0]});
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29f840;
                    if (call.callGuest(8, 0x104698, 0x23dd6c))
                        return;
                    goto done;
                }
                r[5].ud[0] = sxw(r[6].uw[0] - 1);
                r[4].ud[0] = sxw(r[16].uw[0] + 8);
                if (call.callGuest(8, r[2].uw[0], 0x23dd84))
                    return;
                goto called;
            }
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f840;
        if (call.callGuest(8, 0x104698, 0x23dd3c))
            return;
        goto done;
    called:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f860;
            r[5].ud[0] = sxw(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 4});
            if (call.callGuest(8, 0x104698, 0x23dda0))
                return;
        }
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x23dd00, 0x23dd3c, 0x23dd6c, 0x23dd84, 0x23dda0);

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_ROUTINE(0x1e1640, "GetStackInt__FP12RS_STACKDATA", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e1664: goto L1e1664;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1e166c;
        f[12] = word(call, r[4].uw[0] + 0x4);
        if (call.callGuest(8, 0x1110b0, 0x1e1664)) // fptosi
            return;
    L1e1664:
        goto L1e1674;
    L1e166c:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
    L1e1674:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e1640, 0x1e1664);

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_ROUTINE(0x1e16c0, "GetStackString__FP12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        return;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1e16d0, "SetStack__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1e16e8;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, r[3].uw[0] + 0x4) = r[5].uw[0];
    L1e16e8:
        return;
    }


}
