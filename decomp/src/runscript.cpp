// CRunScript: the script VM's value stack (methods at 0x23d980.. in SCUS_971.11) and the stack slots' helpers.
#include "dc/decomp/ps2float.h"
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
            r[2].ud[0] = sxw(DC_FIELD(CRunScript, extCount, call.ram, r[4].uw[0]));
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
        r[3].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            f[12] = DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1e1664)) // fptosi
                return;
        L1e1664:
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e1640, 0x1e1664);

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_ROUTINE(0x1e16c0, "GetStackString__FP12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
        return;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1e16d0, "SetStack__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
            word(call, r[3].uw[0] + 0x4) = r[5].uw[0];
        }
        return;
    }

    // print(RS_STACKDATA *, int): it calls printf, fptodp, fflush.
    DC_ROUTINE(0x23d850, "print__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23d898: goto L23d898;
        case 0x23d8c0: goto L23d8c0;
        case 0x23d8e0: goto L23d8e0;
        case 0x23d8f4: goto L23d8f4;
        case 0x23d908: goto L23d908;
        case 0x23d878: goto L23d878;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        goto L23d910;
    L23d878:
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f7f0;
            r[5].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            if (call.callGuest(8, 0x104698, 0x23d898)) // printf
                return;
        L23d898:
        }
        else
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f7f8;
                r[5].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
                if (call.callGuest(8, 0x104698, 0x23d8c0)) // printf
                    return;
            L23d8c0:
                goto L23d8f4;
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[12] = word(call, r[18].uw[0] + 0x4);
                if (call.callGuest(8, 0x111240, 0x23d8e0)) // fptodp
                    return;
            L23d8e0:
                r[3].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f800;
                r[5] = r[2];
                if (call.callGuest(8, 0x104698, 0x23d8f4)) // printf
                    return;
            }
        }
    L23d8f4:
        r[1].ud[0] = 0x250000;
        r[2].ud[0] = sx(impurePtr(call.ram).reent);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        if (call.callGuest(8, 0x101820, 0x23d908)) // fflush
            return;
    L23d908:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[18].ud[0] = sx(r[18].uw[0] + 0x8);
    L23d910:
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23d878))
                return;
            goto L23d878;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x23d850, 0x23d898, 0x23d8c0, 0x23d8e0, 0x23d8f4, 0x23d908, 0x23d878);

    // OpeningBookDraw(): it calls setbilinear, AllFadeForMenu, MenuTextureReload, CTextureManager::GetTexture,
    // DrawFullSizePicture, GetMenuCommonPutXY, ClsMes::Step, ClsMes::DrawMesWin and others.
    DC_ROUTINE(0x23d580, "OpeningBookDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23d594: goto L23d594;
        case 0x23d5a0: goto L23d5a0;
        case 0x23d5c0: goto L23d5c0;
        case 0x23d5dc: goto L23d5dc;
        case 0x23d5f4: goto L23d5f4;
        case 0x23d624: goto L23d624;
        case 0x23d69c: goto L23d69c;
        case 0x23d634: goto L23d634;
        case 0x23d664: goto L23d664;
        case 0x23d674: goto L23d674;
        case 0x23d684: goto L23d684;
        case 0x23d694: goto L23d694;
        case 0x23d6a4: goto L23d6a4;
        default: break;
        }
        call.open(0x10, saves);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x23d594)) // setbilinear
            return;
    L23d594:
        r[4].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d280, 0x23d5a0)) // AllFadeForMenu
            return;
    L23d5a0:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().openBook.shown));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().openBook.textureBlock));
            if (call.callGuest(8, 0x22d0e0, 0x23d5c0)) // MenuTextureReload
                return;
        L23d5c0:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f738;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x23d5dc)) // CTextureManager::GetTexture
                return;
        L23d5dc:
            r[4] = r[2];
            r[5] = {};
            r[6] = {};
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x2327d0, 0x23d5f4)) // DrawFullSizePicture
                return;
        L23d5f4:
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().openBook.step));
            r[1].ud[0] = r[5].ud[0] < 0x7 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f750;
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                {
                    const uint32_t target = r[3].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x23d624: goto L23d624;
                    case 0x23d69c: goto L23d69c;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L23d624:
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
                if (call.callGuest(8, 0x22d0e0, 0x23d634)) // MenuTextureReload
                    return;
            L23d634:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().openBook.windowWord));
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).alpha = r[2].uw[0];
                r[3].ud[0] = 0x14c;
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes2(call.ram).cellW);
                r[5].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                if (call.callGuest(8, 0x22c0d0, 0x23d664)) // GetMenuCommonPutXY
                    return;
            L23d664:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                if (call.callGuest(8, 0x14dd90, 0x23d674)) // ClsMes::Step
                    return;
            L23d674:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                if (call.callGuest(8, 0x153310, 0x23d684)) // ClsMes::DrawMesWin
                    return;
            L23d684:
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().openBook.fade));
                if (call.callGuest(8, 0x22d280, 0x23d694)) // AllFadeForMenu
                    return;
            L23d694:
                goto L23d6a4;
            L23d69c:
                if (call.callGuest(8, 0x239ba0, 0x23d6a4)) // NameEnterDraw
                    return;
            }
        }
    L23d6a4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23d580, 0x23d594, 0x23d5a0, 0x23d5c0, 0x23d5dc, 0x23d5f4, 0x23d624, 0x23d69c, 0x23d634, 0x23d664,
               0x23d674, 0x23d684, 0x23d694, 0x23d6a4);

    // runerror(const char *): it calls fprintf, exit.
    DC_ROUTINE(0x23d6c0, "runerror__FPCc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23d6e8: goto L23d6e8;
        case 0x23d6f4: goto L23d6f4;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[4];
        r[1].ud[0] = 0x250000;
        r[2].ud[0] = sx(impurePtr(call.ram).reent);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f770;
        if (call.callGuest(8, 0x101bb8, 0x23d6e8)) // fprintf
            return;
    L23d6e8:
        r[4].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x101770, 0x23d6f4)) // exit
            return;
    L23d6f4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23d6c0, 0x23d6e8, 0x23d6f4);

    // stkoverflow(): it calls runerror.
    DC_ROUTINE(0x23d710, "stkoverflow__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23d728: goto L23d728;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f788;
        if (call.callGuest(8, 0x23d6c0, 0x23d728)) // runerror
            return;
    L23d728:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23d710, 0x23d728);

    // chk_int(RS_STACKDATA, funcdata *): it calls fprintf, exit.
    DC_ROUTINE(0x23d740, "chk_int__F12RS_STACKDATAP8funcdata", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23d788: goto L23d788;
        case 0x23d794: goto L23d794;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp() + 0x18) = r[4].ud[0];
        r[6] = r[5];
        r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[3].ud[0] = sx(word(call, call.sp() + 0x18));
        if (r[3].ud[0] == 0)
        {
        }
        else
        {
            r[1].ud[0] = 0x250000;
            r[2].ud[0] = sx(impurePtr(call.ram).reent);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f7a0;
            r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            if (call.callGuest(8, 0x101bb8, 0x23d788)) // fprintf
                return;
        L23d788:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x101770, 0x23d794)) // exit
                return;
        L23d794:
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x23d740, 0x23d788, 0x23d794);

    // divby0error(): it calls runerror.
    DC_ROUTINE(0x23d7f0, "divby0error__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23d808: goto L23d808;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f7d0;
        if (call.callGuest(8, 0x23d6c0, 0x23d808)) // runerror
            return;
    L23d808:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23d7f0, 0x23d808);

    // modby0error(): it calls runerror.
    DC_ROUTINE(0x23d820, "modby0error__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23d838: goto L23d838;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29f7e0;
        if (call.callGuest(8, 0x23d6c0, 0x23d838)) // runerror
            return;
    L23d838:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23d820, 0x23d838);

    // CRunScript::push_str(char *): it calls CRunScript::check_stack.
    DC_ROUTINE(0x23da60, "push_str__10CRunScriptFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23da80: goto L23da80;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x23d980, 0x23da80)) // CRunScript::check_stack
            return;
    L23da80:
        r[4].ud[0] = 2;
        r[3].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
        DC_FIELD(ScriptStackData, type, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]) = r[3].uw[0];
        DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]) = r[16].uw[0];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x23da60, 0x23da80);

    // CRunScript::call_func(funcdata *, vmcode_t *): it calls printf, exit, memset, CRunScript::check_stack.
    DC_ROUTINE(0x23dbb0, "call_func__10CRunScriptFP8funcdataP8vmcode_t", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23dbf4: goto L23dbf4;
        case 0x23dc00: goto L23dc00;
        case 0x23dc84: goto L23dc84;
        case 0x23dc90: goto L23dc90;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[18] = r[6];
        r[3].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackLimit, call.ram, r[4].uw[0]));
        r[2].ud[0] = r[3].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f810;
            if (call.callGuest(8, 0x104698, 0x23dbf4)) // printf
                return;
        L23dbf4:
            r[4].ud[0] = sx(0xfffffffe);
            if (call.callGuest(8, 0x101770, 0x23dc00)) // exit
                return;
        }
    L23dc00:
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[17].uw[0]));
        word(call, r[2].uw[0]) = r[18].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[17].uw[0]));
        word(call, r[2].uw[0] + 0x8) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[17].uw[0]));
        word(call, r[2].uw[0] + 0x4) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ScriptFunction, argCount, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(ScriptFunction, frameSlots, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]) = r[16].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0xc);
        DC_FIELD(CRunScript, callStackTop, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
        r[6].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
        r[3].ud[0] = sx(r[6].uw[0] << 3);
        r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] << 3);
        r[5] = {};
        if (call.callGuest(8, 0x103568, 0x23dc84)) // memset
            return;
    L23dc84:
        r[4] = r[17];
        if (call.callGuest(8, 0x23d980, 0x23dc90)) // CRunScript::check_stack
            return;
    L23dc90:
        r[3].ud[0] = sx(DC_FIELD(ScriptFunction, codeOffset, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x23dbb0, 0x23dbf4, 0x23dc00, 0x23dc84, 0x23dc90);

    // CRunScript::ret_func(): a leaf (no calls).
    DC_ROUTINE(0x23dcc0, "ret_func__10CRunScriptFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0xc);
        DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        DC_FIELD(CRunScript, frameBase, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        DC_FIELD(CRunScript, curFunc, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        return;
    }

    // CRunScript::load(RS_PROG_HEADER *, RS_STACKDATA *, int, RS_CALLDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x23ddc0, "load__10CRunScriptFP14RS_PROG_HEADERP12RS_STACKDATAiP11RS_CALLDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CRunScript, stackBase, call.ram, r[4].uw[0]) = r[6].uw[0];
        DC_FIELD(CRunScript, stackSize, call.ram, r[4].uw[0]) = r[7].uw[0];
        DC_FIELD(CRunScript, callStackBase, call.ram, r[4].uw[0]) = r[8].uw[0];
        DC_FIELD(CRunScript, callStackSize, call.ram, r[4].uw[0]) = r[9].uw[0];
        r[6].ud[0] = sx(r[7].uw[0] << 3);
        r[3].ud[0] = sx(DC_FIELD(CRunScript, stackBase, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        DC_FIELD(CRunScript, stackLimit, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(r[9].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(DC_FIELD(CRunScript, callStackBase, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        DC_FIELD(CRunScript, callStackLimit, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CRunScript, program, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ScriptProgramHeader, codeOffset, call.ram, r[5].uw[0]));
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        DC_FIELD(CRunScript, code, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CRunScript::reload(RS_PROG_HEADER *): a leaf (no calls).
    DC_ROUTINE(0x23de10, "reload__10CRunScriptFP14RS_PROG_HEADER", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CRunScript, program, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ScriptProgramHeader, codeOffset, call.ram, r[5].uw[0]));
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        DC_FIELD(CRunScript, code, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CRunScript::ext_func(...): a leaf (no calls).
    DC_ROUTINE(0x23de30, "ext_func__10CRunScriptFPPFP12RS_STACKDATAi_ii", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CRunScript, extTable, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CRunScript, extCount, call.ram, r[4].uw[0]) = r[6].uw[0];
        return;
    }

    // CRunScript::run(int): it calls printf, CRunScript::check_stack, memset, CRunScript::exe.
    DC_ROUTINE(0x23de70, "run__10CRunScriptFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23dee4: goto L23dee4;
        case 0x23df38: goto L23df38;
        case 0x23df7c: goto L23df7c;
        case 0x23dfa8: goto L23dfa8;
        case 0x23dfcc: goto L23dfcc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, program, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CRunScript, stackBase, call.ram, r[16].uw[0]));
            DC_FIELD(CRunScript, stackTop, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackBase, call.ram, r[16].uw[0]));
            DC_FIELD(CRunScript, callStackTop, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]) = 0;
            if (sd(r[5].ud[0]) < 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CRunScript, program, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            else
            {
                r[6].ud[0] = sx(DC_FIELD(CRunScript, program, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
                r[3].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                r[4] = {};
                goto L23df0c;
            L23dee4:
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                if (r[2].ud[0] == r[5].ud[0])
                {
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                    r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                    DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L23df1c;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                r[3].ud[0] = sx(r[3].uw[0] + 0x8);
            L23df0c:
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x23dee4))
                        return;
                    goto L23dee4;
                }
            }
        L23df1c:
            r[2].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f880;
                if (call.callGuest(8, 0x104698, 0x23df38)) // printf
                    return;
            L23df38:
                r[2].ud[0] = sx(0xffffffff);
                goto L23dfdc;
            }
            r[3].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            DC_FIELD(CRunScript, frameBase, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(CRunScript, stackTop, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4] = r[16];
            if (call.callGuest(8, 0x23d980, 0x23df7c)) // CRunScript::check_stack
                return;
        L23df7c:
            r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]));
            r[6].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
            r[3].ud[0] = sx(r[6].uw[0] << 3);
            r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[16].uw[0]));
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
            r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] << 3);
            r[5] = {};
            if (call.callGuest(8, 0x103568, 0x23dfa8)) // memset
                return;
        L23dfa8:
            r[2].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(CRunScript, finished, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CRunScript, skipping, call.ram, r[16].uw[0]) = 0;
            r[4] = r[16];
            if (call.callGuest(8, 0x23e080, 0x23dfcc)) // CRunScript::exe
                return;
        L23dfcc:
            r[4].ud[0] = sx(DC_FIELD(CRunScript, finished, call.ram, r[16].uw[0]));
            r[2] = {};
            r[3].ud[0] = 1;
            if (r[4].ud[0] == 0) r[2].ud[0] = r[3].ud[0];
        }
    L23dfdc:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x23de70, 0x23dee4, 0x23df38, 0x23df7c, 0x23dfa8, 0x23dfcc);

    // CRunScript::check_program(int): a leaf (no calls).
    DC_ROUTINE(0x23dff0, "check_program__10CRunScriptFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x23e008: goto L23e008;
        default: break;
        }
        r[6].ud[0] = sx(DC_FIELD(CRunScript, program, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
        r[3].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[4] = {};
        goto L23e028;
    L23e008:
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[2].ud[0] == r[5].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            r[3].ud[0] = sx(r[3].uw[0] + 0x8);
        L23e028:
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23e008))
                    return;
                goto L23e008;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x23dff0, 0x23e008);

    // CRunScript::skip(): it calls CRunScript::resume.
    DC_ROUTINE(0x23e050, "skip__10CRunScriptFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23e068: goto L23e068;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 1;
        DC_FIELD(CRunScript, skipping, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x23de40, 0x23e068)) // CRunScript::resume
            return;
    L23e068:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23e050, 0x23e068);

    // CRunScript::exe(vmcode_t *): it calls CRunScript::push, CRunScript::pop, chk_int, CRunScript::push_ptr,
    // CRunScript::push_int, CRunScript::push_str, CRunScript::push_float, is_true and others.
    DC_ROUTINE(0x23e080, "exe__10CRunScriptFP8vmcode_t", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x23f554: goto L23f554;
        case 0x23e0d0: goto L23e0d0;
        case 0x23e32c: goto L23e32c;
        case 0x23e560: goto L23e560;
        case 0x23e5d8: goto L23e5d8;
        case 0x23e510: goto L23e510;
        case 0x23e9e8: goto L23e9e8;
        case 0x23eb28: goto L23eb28;
        case 0x23ec68: goto L23ec68;
        case 0x23eda8: goto L23eda8;
        case 0x23ef10: goto L23ef10;
        case 0x23f044: goto L23f044;
        case 0x23f2ac: goto L23f2ac;
        case 0x23f340: goto L23f340;
        case 0x23e6e8: goto L23e6e8;
        case 0x23f490: goto L23f490;
        case 0x23e5ec: goto L23e5ec;
        case 0x23e67c: goto L23e67c;
        case 0x23e610: goto L23e610;
        case 0x23f460: goto L23f460;
        case 0x23f3dc: goto L23f3dc;
        case 0x23f40c: goto L23f40c;
        case 0x23f514: goto L23f514;
        case 0x23ef8c: goto L23ef8c;
        case 0x23efe8: goto L23efe8;
        case 0x23f234: goto L23f234;
        case 0x23f44c: goto L23f44c;
        case 0x23f530: goto L23f530;
        case 0x23f0dc: goto L23f0dc;
        case 0x23f188: goto L23f188;
        case 0x23e144: goto L23e144;
        case 0x23e15c: goto L23e15c;
        case 0x23e16c: goto L23e16c;
        case 0x23e198: goto L23e198;
        case 0x23e1b0: goto L23e1b0;
        case 0x23e1c0: goto L23e1c0;
        case 0x23e1f0: goto L23e1f0;
        case 0x23e234: goto L23e234;
        case 0x23e24c: goto L23e24c;
        case 0x23e25c: goto L23e25c;
        case 0x23e2a8: goto L23e2a8;
        case 0x23e2c0: goto L23e2c0;
        case 0x23e2d0: goto L23e2d0;
        case 0x23e324: goto L23e324;
        case 0x23e39c: goto L23e39c;
        case 0x23e3b4: goto L23e3b4;
        case 0x23e3c4: goto L23e3c4;
        case 0x23e3ec: goto L23e3ec;
        case 0x23e404: goto L23e404;
        case 0x23e414: goto L23e414;
        case 0x23e440: goto L23e440;
        case 0x23e464: goto L23e464;
        case 0x23e47c: goto L23e47c;
        case 0x23e48c: goto L23e48c;
        case 0x23e4b4: goto L23e4b4;
        case 0x23e4cc: goto L23e4cc;
        case 0x23e4dc: goto L23e4dc;
        case 0x23e508: goto L23e508;
        case 0x23e520: goto L23e520;
        case 0x23e530: goto L23e530;
        case 0x23e558: goto L23e558;
        case 0x23e580: goto L23e580;
        case 0x23e5ac: goto L23e5ac;
        case 0x23e5d0: goto L23e5d0;
        case 0x23e0a0: goto L23e0a0;
        case 0x23e62c: goto L23e62c;
        case 0x23e638: goto L23e638;
        case 0x23e660: goto L23e660;
        case 0x23e698: goto L23e698;
        case 0x23e6a4: goto L23e6a4;
        case 0x23e6cc: goto L23e6cc;
        case 0x23e6f8: goto L23e6f8;
        case 0x23e708: goto L23e708;
        case 0x23e75c: goto L23e75c;
        case 0x23e778: goto L23e778;
        case 0x23e794: goto L23e794;
        case 0x23e7ac: goto L23e7ac;
        case 0x23e7c8: goto L23e7c8;
        case 0x23e7e0: goto L23e7e0;
        case 0x23e770: goto L23e770;
        case 0x23e78c: goto L23e78c;
        case 0x23e7a4: goto L23e7a4;
        case 0x23e7c0: goto L23e7c0;
        case 0x23e7d8: goto L23e7d8;
        case 0x23e7f4: goto L23e7f4;
        case 0x23e8a0: goto L23e8a0;
        case 0x23e8ac: goto L23e8ac;
        case 0x23e8e0: goto L23e8e0;
        case 0x23e90c: goto L23e90c;
        case 0x23e938: goto L23e938;
        case 0x23e964: goto L23e964;
        case 0x23e990: goto L23e990;
        case 0x23e9bc: goto L23e9bc;
        case 0x23e904: goto L23e904;
        case 0x23e930: goto L23e930;
        case 0x23e95c: goto L23e95c;
        case 0x23e988: goto L23e988;
        case 0x23e9b4: goto L23e9b4;
        case 0x23e9e0: goto L23e9e0;
        case 0x23e9f8: goto L23e9f8;
        case 0x23ea08: goto L23ea08;
        case 0x23ea38: goto L23ea38;
        case 0x23ea70: goto L23ea70;
        case 0x23eaac: goto L23eaac;
        case 0x23eae8: goto L23eae8;
        case 0x23eb14: goto L23eb14;
        case 0x23eb20: goto L23eb20;
        case 0x23eb38: goto L23eb38;
        case 0x23eb48: goto L23eb48;
        case 0x23eb78: goto L23eb78;
        case 0x23ebb0: goto L23ebb0;
        case 0x23ebec: goto L23ebec;
        case 0x23ec28: goto L23ec28;
        case 0x23ec54: goto L23ec54;
        case 0x23ec60: goto L23ec60;
        case 0x23ec78: goto L23ec78;
        case 0x23ec88: goto L23ec88;
        case 0x23ecb8: goto L23ecb8;
        case 0x23ecf0: goto L23ecf0;
        case 0x23ed2c: goto L23ed2c;
        case 0x23ed68: goto L23ed68;
        case 0x23ed94: goto L23ed94;
        case 0x23eda0: goto L23eda0;
        case 0x23edb8: goto L23edb8;
        case 0x23edd0: goto L23edd0;
        case 0x23ede0: goto L23ede0;
        case 0x23ee20: goto L23ee20;
        case 0x23ee58: goto L23ee58;
        case 0x23ee94: goto L23ee94;
        case 0x23eed0: goto L23eed0;
        case 0x23eefc: goto L23eefc;
        case 0x23ef08: goto L23ef08;
        case 0x23ef20: goto L23ef20;
        case 0x23ef30: goto L23ef30;
        case 0x23ef44: goto L23ef44;
        case 0x23ef54: goto L23ef54;
        case 0x23ef64: goto L23ef64;
        case 0x23ef84: goto L23ef84;
        case 0x23ef9c: goto L23ef9c;
        case 0x23efac: goto L23efac;
        case 0x23efc0: goto L23efc0;
        case 0x23efd0: goto L23efd0;
        case 0x23efe0: goto L23efe0;
        case 0x23eff8: goto L23eff8;
        case 0x23f008: goto L23f008;
        case 0x23f01c: goto L23f01c;
        case 0x23f02c: goto L23f02c;
        case 0x23f03c: goto L23f03c;
        case 0x23f054: goto L23f054;
        case 0x23f074: goto L23f074;
        case 0x23f09c: goto L23f09c;
        case 0x23f0c8: goto L23f0c8;
        case 0x23f0d4: goto L23f0d4;
        case 0x23f0ec: goto L23f0ec;
        case 0x23f108: goto L23f108;
        case 0x23f118: goto L23f118;
        case 0x23f138: goto L23f138;
        case 0x23f148: goto L23f148;
        case 0x23f174: goto L23f174;
        case 0x23f180: goto L23f180;
        case 0x23f198: goto L23f198;
        case 0x23f1b4: goto L23f1b4;
        case 0x23f1c4: goto L23f1c4;
        case 0x23f1e4: goto L23f1e4;
        case 0x23f1f4: goto L23f1f4;
        case 0x23f220: goto L23f220;
        case 0x23f22c: goto L23f22c;
        case 0x23f244: goto L23f244;
        case 0x23f26c: goto L23f26c;
        case 0x23f298: goto L23f298;
        case 0x23f2a4: goto L23f2a4;
        case 0x23f2bc: goto L23f2bc;
        case 0x23f2dc: goto L23f2dc;
        case 0x23f300: goto L23f300;
        case 0x23f32c: goto L23f32c;
        case 0x23f338: goto L23f338;
        case 0x23f350: goto L23f350;
        case 0x23f36c: goto L23f36c;
        case 0x23f38c: goto L23f38c;
        case 0x23f39c: goto L23f39c;
        case 0x23f3c8: goto L23f3c8;
        case 0x23f3d4: goto L23f3d4;
        case 0x23f404: goto L23f404;
        case 0x23f444: goto L23f444;
        case 0x23f478: goto L23f478;
        case 0x23f4a0: goto L23f4a0;
        case 0x23f4c4: goto L23f4c4;
        case 0x23f4e8: goto L23f4e8;
        case 0x23f50c: goto L23f50c;
        default: break;
        }
        call.open(0xf0, saves);
        word(call, call.sp() + 0x14) = f[21];
        word(call, call.sp() + 0x10) = f[20];
        r[17] = r[4];
        DC_FIELD(CRunScript, pc, call.ram, r[4].uw[0]) = r[5].uw[0];
    L23e0a0:
        r[6].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
        r[5].ud[0] = sx(word(call, r[6].uw[0]));
        r[1].ud[0] = r[5].ud[0] < 0x1f ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29fb80;
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x23f554: goto L23f554;
                case 0x23e0d0: goto L23e0d0;
                case 0x23e32c: goto L23e32c;
                case 0x23e560: goto L23e560;
                case 0x23e5d8: goto L23e5d8;
                case 0x23e510: goto L23e510;
                case 0x23e9e8: goto L23e9e8;
                case 0x23eb28: goto L23eb28;
                case 0x23ec68: goto L23ec68;
                case 0x23eda8: goto L23eda8;
                case 0x23ef10: goto L23ef10;
                case 0x23f044: goto L23f044;
                case 0x23f2ac: goto L23f2ac;
                case 0x23f340: goto L23f340;
                case 0x23e6e8: goto L23e6e8;
                case 0x23f490: goto L23f490;
                case 0x23e5ec: goto L23e5ec;
                case 0x23e67c: goto L23e67c;
                case 0x23e610: goto L23e610;
                case 0x23f460: goto L23f460;
                case 0x23f3dc: goto L23f3dc;
                case 0x23f40c: goto L23f40c;
                case 0x23f514: goto L23f514;
                case 0x23ef8c: goto L23ef8c;
                case 0x23efe8: goto L23efe8;
                case 0x23f234: goto L23f234;
                case 0x23f44c: goto L23f44c;
                case 0x23f530: goto L23f530;
                case 0x23f0dc: goto L23f0dc;
                case 0x23f188: goto L23f188;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L23e0d0:
            r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
            r[3].ud[0] = 0x20;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x10;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 8;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 4;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 2;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 1;
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    goto L23f554;
                                }
                                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                                r[3].ud[0] = sx(r[2].uw[0] << 3);
                                r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4] = r[17];
                                r[5].ud[0] = dword(call, r[2].uw[0]);
                                if (call.callGuest(8, 0x23d9c0, 0x23e144)) // CRunScript::push
                                    return;
                            L23e144:
                                goto L23f554;
                            }
                            r[4].ud[0] = sx(call.sp() + 0x68);
                            r[5] = r[17];
                            if (call.callGuest(8, 0x23db80, 0x23e15c)) // CRunScript::pop
                                return;
                        L23e15c:
                            r[4].ud[0] = dword(call, call.sp() + 0x68);
                            r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                            if (call.callGuest(8, 0x23d740, 0x23e16c)) // chk_int
                                return;
                        L23e16c:
                            r[4].ud[0] = sx(r[2].uw[0] << 3);
                            r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                            r[3].ud[0] = sx(r[2].uw[0] << 3);
                            r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            r[4] = r[17];
                            r[5].ud[0] = dword(call, r[2].uw[0]);
                            if (call.callGuest(8, 0x23d9c0, 0x23e198)) // CRunScript::push
                                return;
                        L23e198:
                            goto L23f554;
                        }
                        r[4].ud[0] = sx(call.sp() + 0x70);
                        r[5] = r[17];
                        if (call.callGuest(8, 0x23db80, 0x23e1b0)) // CRunScript::pop
                            return;
                    L23e1b0:
                        r[4].ud[0] = dword(call, call.sp() + 0x70);
                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x23d740, 0x23e1c0)) // chk_int
                            return;
                    L23e1c0:
                        r[4].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[4] = r[17];
                        r[5].ud[0] = dword(call, r[2].uw[0]);
                        if (call.callGuest(8, 0x23d9c0, 0x23e1f0)) // CRunScript::push
                            return;
                    L23e1f0:
                        goto L23f554;
                    }
                    r[4].ud[0] = 1;
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, r[2].uw[0]) = r[4].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    r[5].ud[0] = dword(call, r[2].uw[0]);
                    if (call.callGuest(8, 0x23d9c0, 0x23e234)) // CRunScript::push
                        return;
                L23e234:
                    goto L23f554;
                }
                r[4].ud[0] = sx(call.sp() + 0x78);
                r[5] = r[17];
                if (call.callGuest(8, 0x23db80, 0x23e24c)) // CRunScript::pop
                    return;
            L23e24c:
                r[4].ud[0] = dword(call, call.sp() + 0x78);
                r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                if (call.callGuest(8, 0x23d740, 0x23e25c)) // chk_int
                    return;
            L23e25c:
                r[5].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                r[4].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[2].uw[0]) = r[5].uw[0];
                r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[4] = r[17];
                r[5].ud[0] = dword(call, r[2].uw[0]);
                if (call.callGuest(8, 0x23d9c0, 0x23e2a8)) // CRunScript::push
                    return;
            L23e2a8:
                goto L23f554;
            }
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5] = r[17];
            if (call.callGuest(8, 0x23db80, 0x23e2c0)) // CRunScript::pop
                return;
        L23e2c0:
            r[4].ud[0] = dword(call, call.sp() + 0x80);
            r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x23d740, 0x23e2d0)) // chk_int
                return;
        L23e2d0:
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            r[4].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            word(call, r[2].uw[0]) = r[5].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4] = r[17];
            r[5].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x23d9c0, 0x23e324)) // CRunScript::push
                return;
        L23e324:
            goto L23f554;
        L23e32c:
            r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
            r[3].ud[0] = 0x20;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x10;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 8;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 4;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 2;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 1;
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    goto L23f554;
                                }
                                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                                r[3].ud[0] = sx(r[2].uw[0] << 3);
                                r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4] = r[17];
                                if (call.callGuest(8, 0x23dac0, 0x23e39c)) // CRunScript::push_ptr
                                    return;
                            L23e39c:
                                goto L23f554;
                            }
                            r[4].ud[0] = sx(call.sp() + 0x88);
                            r[5] = r[17];
                            if (call.callGuest(8, 0x23db80, 0x23e3b4)) // CRunScript::pop
                                return;
                        L23e3b4:
                            r[4].ud[0] = dword(call, call.sp() + 0x88);
                            r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                            if (call.callGuest(8, 0x23d740, 0x23e3c4)) // chk_int
                                return;
                        L23e3c4:
                            r[4].ud[0] = sx(r[2].uw[0] << 3);
                            r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                            r[3].ud[0] = sx(r[2].uw[0] << 3);
                            r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            r[4] = r[17];
                            if (call.callGuest(8, 0x23dac0, 0x23e3ec)) // CRunScript::push_ptr
                                return;
                        L23e3ec:
                            goto L23f554;
                        }
                        r[4].ud[0] = sx(call.sp() + 0x90);
                        r[5] = r[17];
                        if (call.callGuest(8, 0x23db80, 0x23e404)) // CRunScript::pop
                            return;
                    L23e404:
                        r[4].ud[0] = dword(call, call.sp() + 0x90);
                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                        if (call.callGuest(8, 0x23d740, 0x23e414)) // chk_int
                            return;
                    L23e414:
                        r[4].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                        r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x23dac0, 0x23e440)) // CRunScript::push_ptr
                            return;
                    L23e440:
                        goto L23f554;
                    }
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                    r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x23dac0, 0x23e464)) // CRunScript::push_ptr
                        return;
                L23e464:
                    goto L23f554;
                }
                r[4].ud[0] = sx(call.sp() + 0x98);
                r[5] = r[17];
                if (call.callGuest(8, 0x23db80, 0x23e47c)) // CRunScript::pop
                    return;
            L23e47c:
                r[4].ud[0] = dword(call, call.sp() + 0x98);
                r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                if (call.callGuest(8, 0x23d740, 0x23e48c)) // chk_int
                    return;
            L23e48c:
                r[4].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x23dac0, 0x23e4b4)) // CRunScript::push_ptr
                    return;
            L23e4b4:
                goto L23f554;
            }
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = r[17];
            if (call.callGuest(8, 0x23db80, 0x23e4cc)) // CRunScript::pop
                return;
        L23e4cc:
            r[4].ud[0] = dword(call, call.sp() + 0xa0);
            r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x23d740, 0x23e4dc)) // chk_int
                return;
        L23e4dc:
            r[4].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x23dac0, 0x23e508)) // CRunScript::push_ptr
                return;
        L23e508:
            goto L23f554;
        L23e510:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[17];
            if (call.callGuest(8, 0x23db80, 0x23e520)) // CRunScript::pop
                return;
        L23e520:
            r[4].ud[0] = sx(call.sp() + 0xa8);
            r[5] = r[17];
            if (call.callGuest(8, 0x23db80, 0x23e530)) // CRunScript::pop
                return;
        L23e530:
            r[3].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = sx(word(call, call.sp() + 0xac));
            f[1] = word(call, r[3].uw[0]);
            f[0] = word(call, r[3].uw[0] + 0x4);
            word(call, r[2].uw[0]) = f[1];
            word(call, r[2].uw[0] + 0x4) = f[0];
            r[4] = r[17];
            r[5].ud[0] = dword(call, call.sp() + 0x50);
            if (call.callGuest(8, 0x23d9c0, 0x23e558)) // CRunScript::push
                return;
        L23e558:
            goto L23f554;
        L23e560:
            r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[4] = r[17];
                r[5].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
                if (call.callGuest(8, 0x23da10, 0x23e580)) // CRunScript::push_int
                    return;
            L23e580:
                goto L23f554;
            }
            r[3].ud[0] = 3;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
                r[2].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[17].uw[0]));
                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4] = r[17];
                if (call.callGuest(8, 0x23da60, 0x23e5ac)) // CRunScript::push_str
                    return;
            L23e5ac:
                goto L23f554;
            }
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[4] = r[17];
                f[12] = word(call, r[6].uw[0] + 0x8);
                if (call.callGuest(8, 0x23db20, 0x23e5d0)) // CRunScript::push_float
                    return;
            L23e5d0:
                goto L23f554;
            L23e5d8:
                r[3].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] - 0x8);
                DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]) = r[3].uw[0];
                goto L23f554;
            L23e5ec:
                r[3].ud[0] = sx(DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]));
                if (r[3].ud[0] == 0)
                {
                    r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[3].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[17].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
                    if (call.checkpoint(32, 0x23e0a0))
                        return;
                    goto L23e0a0;
                L23e610:
                    r[3].ud[0] = sx(DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]));
                    if (r[3].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5] = r[17];
                        if (call.callGuest(8, 0x23db80, 0x23e62c)) // CRunScript::pop
                            return;
                    L23e62c:
                        r[4].ud[0] = dword(call, call.sp() + 0xb0);
                        if (call.callGuest(8, 0x23d7b0, 0x23e638)) // is_true
                            return;
                    L23e638:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
                            if (r[3].ud[0] != 0)
                            {
                                r[4] = r[17];
                                r[5].ud[0] = 1;
                                if (call.callGuest(8, 0x23da10, 0x23e660)) // CRunScript::push_int
                                    return;
                            }
                        L23e660:
                            r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                            r[3].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[17].uw[0]));
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
                            if (call.checkpoint(32, 0x23e0a0))
                                return;
                            goto L23e0a0;
                        L23e67c:
                            r[3].ud[0] = sx(DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]));
                            if (r[3].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(call.sp() + 0xb8);
                                r[5] = r[17];
                                if (call.callGuest(8, 0x23db80, 0x23e698)) // CRunScript::pop
                                    return;
                            L23e698:
                                r[4].ud[0] = dword(call, call.sp() + 0xb8);
                                if (call.callGuest(8, 0x23d7b0, 0x23e6a4)) // is_true
                                    return;
                            L23e6a4:
                                if (r[2].ud[0] == 0)
                                {
                                    r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
                                    if (r[3].ud[0] != 0)
                                    {
                                        r[4] = r[17];
                                        r[5] = {};
                                        if (call.callGuest(8, 0x23da10, 0x23e6cc)) // CRunScript::push_int
                                            return;
                                    }
                                L23e6cc:
                                    r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                    r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                    r[3].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[17].uw[0]));
                                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                    DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
                                    if (call.checkpoint(32, 0x23e0a0))
                                        return;
                                    goto L23e0a0;
                                L23e6e8:
                                    r[4].ud[0] = sx(call.sp() + 0x58);
                                    r[5] = r[17];
                                    if (call.callGuest(8, 0x23db80, 0x23e6f8)) // CRunScript::pop
                                        return;
                                L23e6f8:
                                    r[4].ud[0] = sx(call.sp() + 0x60);
                                    r[5] = r[17];
                                    if (call.callGuest(8, 0x23db80, 0x23e708)) // CRunScript::pop
                                        return;
                                L23e708:
                                    r[5].ud[0] = sx(word(call, call.sp() + 0x60));
                                    if (r[5].ud[0] == 0)
                                    {
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            r[16].ud[0] = sx(word(call, call.sp() + 0x5c));
                                            r[6].ud[0] = sx(word(call, call.sp() + 0x64));
                                            r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                            r[5].ud[0] = sx(r[3].uw[0] - 0x28);
                                            r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
                                            if (r[1].ud[0] == 0)
                                                goto L23f554;
                                            r[3].ud[0] = 0x2a0000;
                                            r[4].ud[0] = 0x29fb60;
                                            r[3].ud[0] = sx(r[5].uw[0] << 2);
                                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                            r[3].ud[0] = sx(word(call, r[3].uw[0]));
                                            {
                                                const uint32_t target = r[3].uw[0];
                                                if (call.checkpoint(8, target))
                                                    return;
                                                if (call.jump(target))
                                                    return;
                                                switch (target)
                                                {
                                                case 0x23e75c: goto L23e75c;
                                                case 0x23e778: goto L23e778;
                                                case 0x23e794: goto L23e794;
                                                case 0x23e7ac: goto L23e7ac;
                                                case 0x23e7c8: goto L23e7c8;
                                                case 0x23e7e0: goto L23e7e0;
                                                default: break;
                                                }
                                                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                return;
                                            }
                                        L23e75c:
                                            r[5].ud[0] = r[16].ud[0] ^ r[6].ud[0];
                                            r[5].ud[0] = r[5].ud[0] < 0x1 ? 1 : 0;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23e770)) // CRunScript::push_int
                                                return;
                                        L23e770:
                                            goto L23f554;
                                        L23e778:
                                            r[5].ud[0] = r[16].ud[0] ^ r[6].ud[0];
                                            r[5].ud[0] = 0 < r[5].ud[0] ? 1 : 0;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23e78c)) // CRunScript::push_int
                                                return;
                                        L23e78c:
                                            goto L23f554;
                                        L23e794:
                                            r[5].ud[0] = sd(r[6].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23e7a4)) // CRunScript::push_int
                                                return;
                                        L23e7a4:
                                            goto L23f554;
                                        L23e7ac:
                                            r[5].ud[0] = sd(r[16].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                                            r[5].ud[0] = r[5].ud[0] ^ 0x1;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23e7c0)) // CRunScript::push_int
                                                return;
                                        L23e7c0:
                                            goto L23f554;
                                        L23e7c8:
                                            r[5].ud[0] = sd(r[16].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23e7d8)) // CRunScript::push_int
                                                return;
                                        L23e7d8:
                                            goto L23f554;
                                        L23e7e0:
                                            r[5].ud[0] = sd(r[6].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                                            r[5].ud[0] = r[5].ud[0] ^ 0x1;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23e7f4)) // CRunScript::push_int
                                                return;
                                        L23e7f4:
                                            goto L23f554;
                                        }
                                    }
                                    r[4].ud[0] = 1;
                                    if (r[5].ud[0] == r[4].ud[0])
                                    {
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == r[4].ud[0])
                                        {
                                            f[20] = word(call, call.sp() + 0x5c);
                                            f[21] = word(call, call.sp() + 0x64);
                                            goto L23e8ac;
                                        }
                                    }
                                    if (r[5].ud[0] == 0)
                                    {
                                        r[4].ud[0] = sx(word(call, call.sp() + 0x58));
                                        r[3].ud[0] = 1;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            f[20] = word(call, call.sp() + 0x5c);
                                            f[0] = word(call, call.sp() + 0x64);
                                            f[21] = bozo::ps2f::fromInt(f[0]);
                                            goto L23e8ac;
                                        }
                                    }
                                    r[3].ud[0] = 1;
                                    if (r[5].ud[0] == r[3].ud[0])
                                    {
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            f[0] = word(call, call.sp() + 0x5c);
                                            f[20] = bozo::ps2f::fromInt(f[0]);
                                            f[21] = word(call, call.sp() + 0x64);
                                            goto L23e8ac;
                                        }
                                    }
                                    r[1].ud[0] = 0x250000;
                                    r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                    r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                    r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                    r[2].ud[0] = 0x2a0000;
                                    r[5].ud[0] = 0x29f8a0;
                                    r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                    if (call.callGuest(8, 0x101bb8, 0x23e8a0)) // fprintf
                                        return;
                                L23e8a0:
                                    r[4].ud[0] = sx(0xffffffff);
                                    if (call.callGuest(8, 0x101770, 0x23e8ac)) // exit
                                        return;
                                L23e8ac:
                                    r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                    r[5].ud[0] = sx(r[3].uw[0] - 0x28);
                                    r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[3].ud[0] = 0x2a0000;
                                        r[4].ud[0] = 0x29fb40;
                                        r[3].ud[0] = sx(r[5].uw[0] << 2);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[3].ud[0] = sx(word(call, r[3].uw[0]));
                                        {
                                            const uint32_t target = r[3].uw[0];
                                            if (call.checkpoint(8, target))
                                                return;
                                            if (call.jump(target))
                                                return;
                                            switch (target)
                                            {
                                            case 0x23e8e0: goto L23e8e0;
                                            case 0x23e90c: goto L23e90c;
                                            case 0x23e938: goto L23e938;
                                            case 0x23e964: goto L23e964;
                                            case 0x23e990: goto L23e990;
                                            case 0x23e9bc: goto L23e9bc;
                                            default: break;
                                            }
                                            call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                            return;
                                        }
                                    L23e8e0:
                                        r[2].ud[0] = 1;
                                        {
                                            const bool c = bozo::ps2f::eq(f[20], f[21]);
                                            call.leaveCondition(c);
                                            if (c)
                                                goto L23e8f4;
                                        }
                                        r[2] = {};
                                    L23e8f4:
                                        r[5].ud[0] = r[2].ud[0] & 0xff;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23e904)) // CRunScript::push_int
                                            return;
                                    L23e904:
                                        goto L23f554;
                                    L23e90c:
                                        r[2].ud[0] = 1;
                                        {
                                            const bool c = bozo::ps2f::eq(f[20], f[21]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L23e920;
                                        }
                                        r[2] = {};
                                    L23e920:
                                        r[5].ud[0] = r[2].ud[0] & 0xff;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23e930)) // CRunScript::push_int
                                            return;
                                    L23e930:
                                        goto L23f554;
                                    L23e938:
                                        r[2].ud[0] = 1;
                                        {
                                            const bool c = bozo::ps2f::lt(f[21], f[20]);
                                            call.leaveCondition(c);
                                            if (c)
                                                goto L23e94c;
                                        }
                                        r[2] = {};
                                    L23e94c:
                                        r[5].ud[0] = r[2].ud[0] & 0xff;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23e95c)) // CRunScript::push_int
                                            return;
                                    L23e95c:
                                        goto L23f554;
                                    L23e964:
                                        r[2].ud[0] = 1;
                                        {
                                            const bool c = bozo::ps2f::le(f[21], f[20]);
                                            call.leaveCondition(c);
                                            if (c)
                                                goto L23e978;
                                        }
                                        r[2] = {};
                                    L23e978:
                                        r[5].ud[0] = r[2].ud[0] & 0xff;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23e988)) // CRunScript::push_int
                                            return;
                                    L23e988:
                                        goto L23f554;
                                    L23e990:
                                        r[2].ud[0] = 1;
                                        {
                                            const bool c = bozo::ps2f::le(f[21], f[20]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L23e9a4;
                                        }
                                        r[2] = {};
                                    L23e9a4:
                                        r[5].ud[0] = r[2].ud[0] & 0xff;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23e9b4)) // CRunScript::push_int
                                            return;
                                    L23e9b4:
                                        goto L23f554;
                                    L23e9bc:
                                        r[2].ud[0] = 1;
                                        {
                                            const bool c = bozo::ps2f::lt(f[21], f[20]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L23e9d0;
                                        }
                                        r[2] = {};
                                    L23e9d0:
                                        r[5].ud[0] = r[2].ud[0] & 0xff;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23e9e0)) // CRunScript::push_int
                                            return;
                                    L23e9e0:
                                        goto L23f554;
                                    L23e9e8:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23e9f8)) // CRunScript::pop
                                            return;
                                    L23e9f8:
                                        r[4].ud[0] = sx(call.sp() + 0x60);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ea08)) // CRunScript::pop
                                            return;
                                    L23ea08:
                                        r[4].ud[0] = sx(word(call, call.sp() + 0x60));
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[3].ud[0] = sx(word(call, call.sp() + 0x64));
                                                r[2].ud[0] = sx(word(call, call.sp() + 0x5c));
                                                r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23da10, 0x23ea38)) // CRunScript::push_int
                                                    return;
                                            L23ea38:
                                                goto L23f554;
                                            }
                                        }
                                        r[3].ud[0] = 1;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == r[3].ud[0])
                                            {
                                                f[1] = word(call, call.sp() + 0x64);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ea70)) // CRunScript::push_float
                                                    return;
                                            L23ea70:
                                                goto L23f554;
                                            }
                                        }
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                            r[2].ud[0] = 1;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                f[0] = word(call, call.sp() + 0x64);
                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23eaac)) // CRunScript::push_float
                                                    return;
                                            L23eaac:
                                                goto L23f554;
                                            }
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[4].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                f[1] = word(call, call.sp() + 0x64);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[0] = bozo::ps2f::fromInt(f[0]);
                                                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23eae8)) // CRunScript::push_float
                                                    return;
                                            L23eae8:
                                                goto L23f554;
                                            }
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29f8e0;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23eb14)) // fprintf
                                            return;
                                    L23eb14:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23eb20)) // exit
                                            return;
                                    L23eb20:
                                        goto L23f554;
                                    L23eb28:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23eb38)) // CRunScript::pop
                                            return;
                                    L23eb38:
                                        r[4].ud[0] = sx(call.sp() + 0x60);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23eb48)) // CRunScript::pop
                                            return;
                                    L23eb48:
                                        r[4].ud[0] = sx(word(call, call.sp() + 0x60));
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[3].ud[0] = sx(word(call, call.sp() + 0x64));
                                                r[2].ud[0] = sx(word(call, call.sp() + 0x5c));
                                                r[5].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23da10, 0x23eb78)) // CRunScript::push_int
                                                    return;
                                            L23eb78:
                                                goto L23f554;
                                            }
                                        }
                                        r[3].ud[0] = 1;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == r[3].ud[0])
                                            {
                                                f[1] = word(call, call.sp() + 0x64);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ebb0)) // CRunScript::push_float
                                                    return;
                                            L23ebb0:
                                                goto L23f554;
                                            }
                                        }
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                            r[2].ud[0] = 1;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                f[0] = word(call, call.sp() + 0x64);
                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ebec)) // CRunScript::push_float
                                                    return;
                                            L23ebec:
                                                goto L23f554;
                                            }
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[4].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                f[1] = word(call, call.sp() + 0x64);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[0] = bozo::ps2f::fromInt(f[0]);
                                                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ec28)) // CRunScript::push_float
                                                    return;
                                            L23ec28:
                                                goto L23f554;
                                            }
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29f920;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23ec54)) // fprintf
                                            return;
                                    L23ec54:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23ec60)) // exit
                                            return;
                                    L23ec60:
                                        goto L23f554;
                                    L23ec68:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ec78)) // CRunScript::pop
                                            return;
                                    L23ec78:
                                        r[4].ud[0] = sx(call.sp() + 0x60);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ec88)) // CRunScript::pop
                                            return;
                                    L23ec88:
                                        r[4].ud[0] = sx(word(call, call.sp() + 0x60));
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[3].ud[0] = sx(word(call, call.sp() + 0x64));
                                                r[2].ud[0] = sx(word(call, call.sp() + 0x5c));
                                                r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23da10, 0x23ecb8)) // CRunScript::push_int
                                                    return;
                                            L23ecb8:
                                                goto L23f554;
                                            }
                                        }
                                        r[3].ud[0] = 1;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == r[3].ud[0])
                                            {
                                                f[1] = word(call, call.sp() + 0x64);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ecf0)) // CRunScript::push_float
                                                    return;
                                            L23ecf0:
                                                goto L23f554;
                                            }
                                        }
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                            r[2].ud[0] = 1;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                f[0] = word(call, call.sp() + 0x64);
                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ed2c)) // CRunScript::push_float
                                                    return;
                                            L23ed2c:
                                                goto L23f554;
                                            }
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[4].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                f[0] = word(call, call.sp() + 0x5c);
                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                f[0] = word(call, call.sp() + 0x64);
                                                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ed68)) // CRunScript::push_float
                                                    return;
                                            L23ed68:
                                                goto L23f554;
                                            }
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29f960;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23ed94)) // fprintf
                                            return;
                                    L23ed94:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23eda0)) // exit
                                            return;
                                    L23eda0:
                                        goto L23f554;
                                    L23eda8:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23edb8)) // CRunScript::pop
                                            return;
                                    L23edb8:
                                        r[16].ud[0] = sx(call.sp() + 0x5c);
                                        r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                        if (r[2].ud[0] == 0)
                                        {
                                            if (call.callGuest(8, 0x23d7f0, 0x23edd0)) // divby0error
                                                return;
                                        }
                                    L23edd0:
                                        r[4].ud[0] = sx(call.sp() + 0x60);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ede0)) // CRunScript::pop
                                            return;
                                    L23ede0:
                                        r[4].ud[0] = sx(word(call, call.sp() + 0x60));
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[3].ud[0] = sx(word(call, call.sp() + 0x64));
                                                r[2].ud[0] = sx(word(call, r[16].uw[0]));
                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                if (r[2].ud[0] == 0)
                                                {
                                                    call.ctx->pc = 0x23ee0c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                }
                                                r[5].ud[0] = call.ctx->lo;
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23da10, 0x23ee20)) // CRunScript::push_int
                                                    return;
                                            L23ee20:
                                                goto L23f554;
                                            }
                                        }
                                        r[3].ud[0] = 1;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == r[3].ud[0])
                                            {
                                                f[1] = word(call, call.sp() + 0x64);
                                                f[0] = word(call, r[16].uw[0]);
                                                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ee58)) // CRunScript::push_float
                                                    return;
                                            L23ee58:
                                                goto L23f554;
                                            }
                                        }
                                        if (r[4].ud[0] == 0)
                                        {
                                            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                            r[2].ud[0] = 1;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                f[0] = word(call, call.sp() + 0x64);
                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                f[0] = word(call, r[16].uw[0]);
                                                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23ee94)) // CRunScript::push_float
                                                    return;
                                            L23ee94:
                                                goto L23f554;
                                            }
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[4].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                            if (r[2].ud[0] == 0)
                                            {
                                                f[0] = word(call, r[16].uw[0]);
                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                f[0] = word(call, call.sp() + 0x64);
                                                f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23db20, 0x23eed0)) // CRunScript::push_float
                                                    return;
                                            L23eed0:
                                                goto L23f554;
                                            }
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29f990;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23eefc)) // fprintf
                                            return;
                                    L23eefc:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23ef08)) // exit
                                            return;
                                    L23ef08:
                                        goto L23f554;
                                    L23ef10:
                                        r[4].ud[0] = sx(call.sp() + 0xc0);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ef20)) // CRunScript::pop
                                            return;
                                    L23ef20:
                                        r[4].ud[0] = dword(call, call.sp() + 0xc0);
                                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        if (call.callGuest(8, 0x23d740, 0x23ef30)) // chk_int
                                            return;
                                    L23ef30:
                                        r[16] = r[2];
                                        if (r[16].ud[0] == 0)
                                        {
                                            if (call.callGuest(8, 0x23d820, 0x23ef44)) // modby0error
                                                return;
                                        }
                                    L23ef44:
                                        r[4].ud[0] = sx(call.sp() + 0xc8);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ef54)) // CRunScript::pop
                                            return;
                                    L23ef54:
                                        r[4].ud[0] = dword(call, call.sp() + 0xc8);
                                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        if (call.callGuest(8, 0x23d740, 0x23ef64)) // chk_int
                                            return;
                                    L23ef64:
                                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[16].uw[0]);
                                        if (r[16].ud[0] == 0)
                                        {
                                            call.ctx->pc = 0x23ef70; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                        }
                                        r[5].ud[0] = call.ctx->hi;
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23ef84)) // CRunScript::push_int
                                            return;
                                    L23ef84:
                                        goto L23f554;
                                    L23ef8c:
                                        r[4].ud[0] = sx(call.sp() + 0xd0);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23ef9c)) // CRunScript::pop
                                            return;
                                    L23ef9c:
                                        r[4].ud[0] = dword(call, call.sp() + 0xd0);
                                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        if (call.callGuest(8, 0x23d740, 0x23efac)) // chk_int
                                            return;
                                    L23efac:
                                        r[16] = r[2];
                                        r[4].ud[0] = sx(call.sp() + 0xd8);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23efc0)) // CRunScript::pop
                                            return;
                                    L23efc0:
                                        r[4].ud[0] = dword(call, call.sp() + 0xd8);
                                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        if (call.callGuest(8, 0x23d740, 0x23efd0)) // chk_int
                                            return;
                                    L23efd0:
                                        r[5].ud[0] = r[16].ud[0] & r[2].ud[0];
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23efe0)) // CRunScript::push_int
                                            return;
                                    L23efe0:
                                        goto L23f554;
                                    L23efe8:
                                        r[4].ud[0] = sx(call.sp() + 0xe0);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23eff8)) // CRunScript::pop
                                            return;
                                    L23eff8:
                                        r[4].ud[0] = dword(call, call.sp() + 0xe0);
                                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        if (call.callGuest(8, 0x23d740, 0x23f008)) // chk_int
                                            return;
                                    L23f008:
                                        r[16] = r[2];
                                        r[4].ud[0] = sx(call.sp() + 0xe8);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f01c)) // CRunScript::pop
                                            return;
                                    L23f01c:
                                        r[4].ud[0] = dword(call, call.sp() + 0xe8);
                                        r[5].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        if (call.callGuest(8, 0x23d740, 0x23f02c)) // chk_int
                                            return;
                                    L23f02c:
                                        r[5].ud[0] = r[16].ud[0] | r[2].ud[0];
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x23da10, 0x23f03c)) // CRunScript::push_int
                                            return;
                                    L23f03c:
                                        goto L23f554;
                                    L23f044:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f054)) // CRunScript::pop
                                            return;
                                    L23f054:
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x5c));
                                            r[5].ud[0] = sx(0 - r[2].uw[0]);
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23f074)) // CRunScript::push_int
                                                return;
                                        L23f074:
                                            goto L23f554;
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            f[0] = word(call, call.sp() + 0x5c);
                                            f[12] = f[0] ^ 0x80000000;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23db20, 0x23f09c)) // CRunScript::push_float
                                                return;
                                        L23f09c:
                                            goto L23f554;
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29f9d0;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23f0c8)) // fprintf
                                            return;
                                    L23f0c8:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23f0d4)) // exit
                                            return;
                                    L23f0d4:
                                        goto L23f554;
                                    L23f0dc:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f0ec)) // CRunScript::pop
                                            return;
                                    L23f0ec:
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            f[0] = word(call, call.sp() + 0x5c);
                                            f[12] = bozo::ps2f::fromInt(f[0]);
                                            if (call.callGuest(8, 0x11d8a0, 0x23f108)) // sinf
                                                return;
                                        L23f108:
                                            r[4] = r[17];
                                            f[12] = f[0];
                                            if (call.callGuest(8, 0x23db20, 0x23f118)) // CRunScript::push_float
                                                return;
                                        L23f118:
                                            goto L23f554;
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            f[12] = word(call, call.sp() + 0x5c);
                                            if (call.callGuest(8, 0x11d8a0, 0x23f138)) // sinf
                                                return;
                                        L23f138:
                                            r[4] = r[17];
                                            f[12] = f[0];
                                            if (call.callGuest(8, 0x23db20, 0x23f148)) // CRunScript::push_float
                                                return;
                                        L23f148:
                                            goto L23f554;
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29fa10;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23f174)) // fprintf
                                            return;
                                    L23f174:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23f180)) // exit
                                            return;
                                    L23f180:
                                        goto L23f554;
                                    L23f188:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f198)) // CRunScript::pop
                                            return;
                                    L23f198:
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            f[0] = word(call, call.sp() + 0x5c);
                                            f[12] = bozo::ps2f::fromInt(f[0]);
                                            if (call.callGuest(8, 0x11d6b0, 0x23f1b4)) // cosf
                                                return;
                                        L23f1b4:
                                            r[4] = r[17];
                                            f[12] = f[0];
                                            if (call.callGuest(8, 0x23db20, 0x23f1c4)) // CRunScript::push_float
                                                return;
                                        L23f1c4:
                                            goto L23f554;
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            f[12] = word(call, call.sp() + 0x5c);
                                            if (call.callGuest(8, 0x11d6b0, 0x23f1e4)) // cosf
                                                return;
                                        L23f1e4:
                                            r[4] = r[17];
                                            f[12] = f[0];
                                            if (call.callGuest(8, 0x23db20, 0x23f1f4)) // CRunScript::push_float
                                                return;
                                        L23f1f4:
                                            goto L23f554;
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29fa50;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23f220)) // fprintf
                                            return;
                                    L23f220:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23f22c)) // exit
                                            return;
                                    L23f22c:
                                        goto L23f554;
                                    L23f234:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f244)) // CRunScript::pop
                                            return;
                                    L23f244:
                                        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(word(call, call.sp() + 0x5c));
                                            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                                            r[2].ud[0] = r[2].ud[0] ^ 0x1;
                                            r[5].ud[0] = r[2].ud[0] & 0xff;
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23f26c)) // CRunScript::push_int
                                                return;
                                        L23f26c:
                                            goto L23f554;
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29fa90;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23f298)) // fprintf
                                            return;
                                    L23f298:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23f2a4)) // exit
                                            return;
                                    L23f2a4:
                                        goto L23f554;
                                    L23f2ac:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f2bc)) // CRunScript::pop
                                            return;
                                    L23f2bc:
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            f[0] = word(call, call.sp() + 0x5c);
                                            f[12] = bozo::ps2f::fromInt(f[0]);
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23db20, 0x23f2dc)) // CRunScript::push_float
                                                return;
                                        L23f2dc:
                                            goto L23f554;
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[4] = r[17];
                                            f[12] = word(call, call.sp() + 0x5c);
                                            if (call.callGuest(8, 0x23db20, 0x23f300)) // CRunScript::push_float
                                                return;
                                        L23f300:
                                            goto L23f554;
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29fac0;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23f32c)) // fprintf
                                            return;
                                    L23f32c:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23f338)) // exit
                                            return;
                                    L23f338:
                                        goto L23f554;
                                    L23f340:
                                        r[4].ud[0] = sx(call.sp() + 0x58);
                                        r[5] = r[17];
                                        if (call.callGuest(8, 0x23db80, 0x23f350)) // CRunScript::pop
                                            return;
                                    L23f350:
                                        r[3].ud[0] = sx(word(call, call.sp() + 0x58));
                                        if (r[3].ud[0] == 0)
                                        {
                                            r[5].ud[0] = sx(word(call, call.sp() + 0x5c));
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23da10, 0x23f36c)) // CRunScript::push_int
                                                return;
                                        L23f36c:
                                            goto L23f554;
                                        }
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            f[12] = word(call, call.sp() + 0x5c);
                                            if (call.callGuest(8, 0x1110b0, 0x23f38c)) // fptosi
                                                return;
                                        L23f38c:
                                            r[4] = r[17];
                                            r[5] = r[2];
                                            if (call.callGuest(8, 0x23da10, 0x23f39c)) // CRunScript::push_int
                                                return;
                                        L23f39c:
                                            goto L23f554;
                                        }
                                        r[1].ud[0] = 0x250000;
                                        r[2].ud[0] = sx(impurePtr(call.ram).reent);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, curFunc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                        r[2].ud[0] = 0x2a0000;
                                        r[5].ud[0] = 0x29fb00;
                                        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x101bb8, 0x23f3c8)) // fprintf
                                            return;
                                    L23f3c8:
                                        r[4].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x101770, 0x23f3d4)) // exit
                                            return;
                                    L23f3d4:
                                        goto L23f554;
                                    L23f3dc:
                                        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                                        r[2].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
                                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                                        DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]) = r[2].uw[0];
                                        r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                        r[4].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
                                        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                                        if (call.callGuest(8, 0x23d850, 0x23f404)) // print
                                            return;
                                    L23f404:
                                        goto L23f554;
                                    L23f40c:
                                        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                                        r[4].ud[0] = sx(r[3].uw[0] << 3);
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
                                        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
                                        DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]) = r[3].uw[0];
                                        r[3].ud[0] = sx(DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]));
                                        if (r[3].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                            r[4] = r[17];
                                            r[5].ud[0] = sx(DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]));
                                            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                                            if (call.callGuest(8, 0x23dd00, 0x23f444)) // CRunScript::ext
                                                return;
                                        L23f444:
                                            goto L23f554;
                                        L23f44c:
                                            r[3].ud[0] = 1;
                                            DC_FIELD(CRunScript, finished, call.ram, r[17].uw[0]) = r[3].uw[0];
                                            DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = 0;
                                            goto L23f568;
                                        L23f460:
                                            r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
                                            r[2].ud[0] = sx(DC_FIELD(CRunScript, code, call.ram, r[17].uw[0]));
                                            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x23dbb0, 0x23f478)) // CRunScript::call_func
                                                return;
                                        L23f478:
                                            DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[2].uw[0];
                                            r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                            r[3].ud[0] = sx(r[3].uw[0] - 0xc);
                                            DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
                                            goto L23f554;
                                        L23f490:
                                            r[4].ud[0] = sx(call.sp() + 0x50);
                                            r[5] = r[17];
                                            if (call.callGuest(8, 0x23db80, 0x23f4a0)) // CRunScript::pop
                                                return;
                                        L23f4a0:
                                            r[3].ud[0] = sx(DC_FIELD(CRunScript, callStackTop, call.ram, r[17].uw[0]));
                                            r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackBase, call.ram, r[17].uw[0]));
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = sx(DC_FIELD(CRunScript, frameBase, call.ram, r[17].uw[0]));
                                                DC_FIELD(CRunScript, stackTop, call.ram, r[17].uw[0]) = r[2].uw[0];
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x23dcc0, 0x23f4c4)) // CRunScript::ret_func
                                                    return;
                                            L23f4c4:
                                                DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[2].uw[0];
                                            }
                                            else
                                            {
                                                r[2].ud[0] = sx(word(call, call.sp() + 0x54));
                                                DC_FIELD(CRunScript, result, call.ram, r[17].uw[0]) = r[2].uw[0];
                                                r[4] = r[17];
                                                r[5].ud[0] = dword(call, call.sp() + 0x50);
                                                if (call.callGuest(8, 0x23d9c0, 0x23f4e8)) // CRunScript::push
                                                    return;
                                            L23f4e8:
                                                DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = 0;
                                                r[3].ud[0] = 1;
                                                DC_FIELD(CRunScript, finished, call.ram, r[17].uw[0]) = r[3].uw[0];
                                                goto L23f568;
                                            }
                                            r[4] = r[17];
                                            r[5].ud[0] = dword(call, call.sp() + 0x50);
                                            if (call.callGuest(8, 0x23d9c0, 0x23f50c)) // CRunScript::push
                                                return;
                                        L23f50c:
                                            goto L23f554;
                                        L23f514:
                                            r[3].ud[0] = sx(DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]));
                                            if (r[3].ud[0] == 0)
                                            {
                                                r[3].ud[0] = sx(r[6].uw[0] + 0xc);
                                                DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
                                                goto L23f568;
                                            L23f530:
                                                r[3].ud[0] = sx(DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]));
                                                if (r[3].ud[0] != 0)
                                                {
                                                    DC_FIELD(CRunScript, skipping, call.ram, r[17].uw[0]) = 0;
                                                    r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
                                                    r[3].ud[0] = sx(r[3].uw[0] + 0xc);
                                                    DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
                                                    goto L23f568;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L23f554:
        r[3].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + 0xc);
        DC_FIELD(CRunScript, pc, call.ram, r[17].uw[0]) = r[3].uw[0];
        if (call.checkpoint(32, 0x23e0a0))
            return;
        goto L23e0a0;
    L23f568:
        f[21] = word(call, call.sp() + 0x14);
        f[20] = word(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x23e080, 0x23f554, 0x23e0d0, 0x23e32c, 0x23e560, 0x23e5d8, 0x23e510, 0x23e9e8, 0x23eb28, 0x23ec68,
               0x23eda8, 0x23ef10, 0x23f044, 0x23f2ac, 0x23f340, 0x23e6e8, 0x23f490, 0x23e5ec, 0x23e67c, 0x23e610,
               0x23f460, 0x23f3dc, 0x23f40c, 0x23f514, 0x23ef8c, 0x23efe8, 0x23f234, 0x23f44c, 0x23f530, 0x23f0dc,
               0x23f188, 0x23e144, 0x23e15c, 0x23e16c, 0x23e198, 0x23e1b0, 0x23e1c0, 0x23e1f0, 0x23e234, 0x23e24c,
               0x23e25c, 0x23e2a8, 0x23e2c0, 0x23e2d0, 0x23e324, 0x23e39c, 0x23e3b4, 0x23e3c4, 0x23e3ec, 0x23e404,
               0x23e414, 0x23e440, 0x23e464, 0x23e47c, 0x23e48c, 0x23e4b4, 0x23e4cc, 0x23e4dc, 0x23e508, 0x23e520,
               0x23e530, 0x23e558, 0x23e580, 0x23e5ac, 0x23e5d0, 0x23e0a0, 0x23e62c, 0x23e638, 0x23e660, 0x23e698,
               0x23e6a4, 0x23e6cc, 0x23e6f8, 0x23e708, 0x23e75c, 0x23e778, 0x23e794, 0x23e7ac, 0x23e7c8, 0x23e7e0,
               0x23e770, 0x23e78c, 0x23e7a4, 0x23e7c0, 0x23e7d8, 0x23e7f4, 0x23e8a0, 0x23e8ac, 0x23e8e0, 0x23e90c,
               0x23e938, 0x23e964, 0x23e990, 0x23e9bc, 0x23e904, 0x23e930, 0x23e95c, 0x23e988, 0x23e9b4, 0x23e9e0,
               0x23e9f8, 0x23ea08, 0x23ea38, 0x23ea70, 0x23eaac, 0x23eae8, 0x23eb14, 0x23eb20, 0x23eb38, 0x23eb48,
               0x23eb78, 0x23ebb0, 0x23ebec, 0x23ec28, 0x23ec54, 0x23ec60, 0x23ec78, 0x23ec88, 0x23ecb8, 0x23ecf0,
               0x23ed2c, 0x23ed68, 0x23ed94, 0x23eda0, 0x23edb8, 0x23edd0, 0x23ede0, 0x23ee20, 0x23ee58, 0x23ee94,
               0x23eed0, 0x23eefc, 0x23ef08, 0x23ef20, 0x23ef30, 0x23ef44, 0x23ef54, 0x23ef64, 0x23ef84, 0x23ef9c,
               0x23efac, 0x23efc0, 0x23efd0, 0x23efe0, 0x23eff8, 0x23f008, 0x23f01c, 0x23f02c, 0x23f03c, 0x23f054,
               0x23f074, 0x23f09c, 0x23f0c8, 0x23f0d4, 0x23f0ec, 0x23f108, 0x23f118, 0x23f138, 0x23f148, 0x23f174,
               0x23f180, 0x23f198, 0x23f1b4, 0x23f1c4, 0x23f1e4, 0x23f1f4, 0x23f220, 0x23f22c, 0x23f244, 0x23f26c,
               0x23f298, 0x23f2a4, 0x23f2bc, 0x23f2dc, 0x23f300, 0x23f32c, 0x23f338, 0x23f350, 0x23f36c, 0x23f38c,
               0x23f39c, 0x23f3c8, 0x23f3d4, 0x23f404, 0x23f444, 0x23f478, 0x23f4a0, 0x23f4c4, 0x23f4e8, 0x23f50c);

    // CRunScript::resume(): it calls CRunScript::exe.
    DC_ROUTINE(0x23de40, "resume__10CRunScriptFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23de5c: goto L23de5c;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(DC_FIELD(CRunScript, pc, call.ram, r[4].uw[0]));
        if (r[5].ud[0] != 0)
        {
            if (call.callGuest(8, 0x23e080, 0x23de5c)) // CRunScript::exe
                return;
        }
    L23de5c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23de40, 0x23de5c);

    // CRunScript::CRunScript(): a leaf (no calls).
    DC_ROUTINE(0x23d940, "__ct__10CRunScriptFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CRunScript, stackBase, call.ram, r[4].uw[0]));
        DC_FIELD(CRunScript, stackTop, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, stackBase, call.ram, r[4].uw[0]));
        DC_FIELD(CRunScript, stackLimit, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackBase, call.ram, r[4].uw[0]));
        DC_FIELD(CRunScript, callStackTop, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CRunScript, callStackBase, call.ram, r[4].uw[0]));
        DC_FIELD(CRunScript, callStackLimit, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CRunScript, pc, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CRunScript, extCount, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CRunScript, stackSize, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CRunScript, callStackSize, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CRunScript, skipping, call.ram, r[4].uw[0]) = 0;
        r[2] = r[4];
        return;
    }
}
