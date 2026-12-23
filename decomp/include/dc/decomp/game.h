// Dark Cloud decompilation: a routine in its native form, an ordinary C++ function (decomp/README.md, "A
// routine"): parameters, locals and calls as in any program, no guest register and no label.
//
//   // int BtMiniChrSelect_Loop(): one frame of the character select; 1 once it closed.
//   DC_FUNCTION(0x1d32d0, "BtMiniChrSelect_Loop__Fv", int, BtMiniChrSelect_Loop, ())
//   {
//       ...
//       StartQuickChange(w.readBuffer, 0x17, item, w.btMiniChr);
//
// A call goes through the callee's Function object, whatever answers there (a native routine, one still in the register
// form, the engine's library), and takes the EE time the original's does. When the thread has to stop in one (an event
// due), the routine's C++ stack is set aside and goes on when the thread does (core/install.cpp).
#pragma once

#include "dc/decomp/guest.h"
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/types.h"

#include <compare>
#include <cstring>
#include <cstdint>
#include <memory>
#include <tuple>
#include <type_traits>

namespace bozo::vu0
{
}

namespace dc::decomp
{
    // A frame on the game's stack, from 0: the original reads some values it never set (a chest's height as it looks for
    // a free place), whatever its stack held. (DC_STACK_JUNK, a test's: from that word.)
    inline void cleared(uint32_t sp, uint32_t size)
    {
        if (g_junk) [[unlikely]]
            fillFrame(g_machine.ram, sp, size);
        else
            std::memset(at(g_machine.ram, sp, size), 0, size);
    }

    // A local the routine hands out by address: on the thread's own stack in the game's memory, for the routine's time.
    template <typename T>
    class Local
    {
    public:
        Local() { g_machine.ctx->r[29].sd[0] = g_machine.ctx->r[29].sw[0] - kSize; address_ = g_machine.ctx->r[29].uw[0]; cleared(address_, kSize); }
        ~Local() { g_machine.ctx->r[29].sd[0] = g_machine.ctx->r[29].sw[0] + kSize; }
        Local(const Local &) = delete;
        Local &operator=(const Local &) = delete;
        Pointer<T> operator&() const { return Pointer<T>(address_); }
        T *operator->() const { return Pointer<T>(address_).get(); }
        T &operator*() const { return *Pointer<T>(address_); }

    private:
        static constexpr int32_t kSize = (sizeof(T) + 15) & ~15;
        uint32_t address_;
    };

    // A value handed to a call by its address, for the call's time.
    template <typename T>
    class Temporary : public Local<T>
    {
    public:
        template <typename... A>
        explicit Temporary(A... a) { **this = T{a...}; }
        operator Address() const { return &static_cast<const Local<T> &>(*this); }
    };

    // AddressOf(): the arithmetic alone, nothing of the object is read.
    template <typename T, typename Member>
    auto memberAt(Pointer<T> base, Member member)
    {
        constexpr uintptr_t kAnywhere = uintptr_t{1} << 40;
        auto &m = member(*reinterpret_cast<T *>(kAnywhere));
        return Pointer<std::remove_extent_t<std::remove_reference_t<decltype(m)>>>(base.address + static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&m) - kAnywhere));
    }

    // Sixteen bytes moved at once.
    struct Quad // (not alignas(16): see Vec4)
    {
        uint64_t low = 0, high = 0;
    };

    // The vector unit's registers (R5900Context::vu0_vf), where the original computes with them: a vector to one and
    // back. The operations are the engine's (vu0::mul...).
    namespace vu0 = bozo::vu0;
    template <typename Vector>
    void loadVector(Vector &v, Address from)
    {
        std::memcpy(&v, Pointer<Quad>(from.address & ~15u).get(), sizeof(Quad));
    }
    template <typename Vector>
    void storeVector(const Vector &v, Address to)
    {
        std::memcpy(Pointer<Quad>(to.address & ~15u).get(), &v, sizeof(Quad));
    }

    // The routine's locals it hands out by address, as the original lays them out: `frame + 0x20` is one's address.
    template <uint32_t Size>
    class Frame
    {
    public:
        Frame()
        {
            move(-static_cast<int32_t>(Size));
            base_ = g_machine.ctx->r[29].uw[0];
            cleared(base_, Size);
        }
        ~Frame() { move(static_cast<int32_t>(Size)); }
        Frame(const Frame &) = delete;
        Frame &operator=(const Frame &) = delete;
        uint32_t operator+(uint32_t offset) const { return base_ + offset; }

    private:
        uint32_t base_;
        static void move(int32_t by) { g_machine.ctx->r[29].sd[0] = static_cast<int32_t>(g_machine.ctx->r[29].uw[0] + static_cast<uint32_t>(by)); }
    };

    inline Float asFloat(uint32_t bits) { return Float::raw(bits); }
    // An unsigned number as a float: the PS2 only converts signed ones, so one with its top bit set goes at half its size.
    inline Float fromUnsigned(uint32_t n)
    {
        if (int(n) >= 0)
            return Float(int(n));
        Float half = Float(int((n >> 1) | (n & 1)));
        return half + half;
    }
    inline Float magnitude(Float f) { return Float::raw(f.bits & 0x7fffffffu); }
    // The high word of a signed product.
    constexpr int highProduct(int a, int b) { return static_cast<int>((static_cast<int64_t>(a) * b) >> 32); }

    // core/install.cpp
    // The arguments in the thread's registers, the result there after it. `named`: called by name, not by a computed
    // address (a routine that calls itself so returns as the generated code's do: Machine::Level).
    void callRoutine(uint32_t address, bool named = false);
    // One of the port's places inside a routine (runtime/dc_port.cpp), named by the original's address there: the registers it
    // reads, and the one it answers in.
    void enableInterrupts(); // the interrupt handlers' last instruction (ei)
    struct PortRegister
    {
        int number;
        uint32_t value;
        PortRegister(int n, Address v) : number(n), value(v.address) {}
    };
    uint64_t portSite64(uint32_t site, std::initializer_list<PortRegister> taken = {}, int answer = 2);
    inline int portSite(uint32_t site, std::initializer_list<PortRegister> taken = {}, int answer = 2) { return static_cast<int>(portSite64(site, taken, answer)); }
    void loopTurned();                  // a loop's turn back: its EE time, and a stop when an event is due
    void jumpTable();                   // a switch the original makes through a jump table: a jump by a register

    // A part of a routine in the register form, in the native one: its calls and its stops. The routine keeps its own
    // labels for a thread that starts from the guest's state alone (a save state loaded).
    void nativePart(const Call &call, void (*body)(void *), void *of);
    template <typename F>
    void native(const Call &call, F part)
    {
        nativePart(call, [](void *of) { (*static_cast<F *>(of))(); }, std::addressof(part));
    }

    // while (turn(more)): the loop's condition, with the time of the original's branch back when it goes on.
    inline bool turn(bool more)
    {
        if (more)
            loopTurned();
        return more;
    }
    template <typename T>
    bool turn(Pointer<T> p) { return turn(p != nullptr); }

    // Constants moved to a local.
    inline void copyBytes(Address to, Address from, int bytes) { std::memcpy(at(g_machine.ram, to.address, bytes), at(g_machine.ram, from.address, bytes), bytes); }

    // An array's first values: setAll(sizes, {3, 1, 3}).
    template <typename T, std::size_t N>
    void setAll(Pointer<T> to, const std::type_identity_t<T> (&values)[N])
    {
        for (std::size_t i = 0; i < N; i++)
            to[static_cast<int>(i)] = values[i];
    }

    // An object copied as the original's loop does, `step` bytes a turn: read, then written; then what is left.
    inline void copyBlock(Address to, Address from, int bytes, int step)
    {
        const int unit = step >= 16 ? 16 : 4;
        do
        {
            uint32_t words[16];
            for (int i = 0; i < step; i += unit)
                std::memcpy(words + i / 4, at(g_machine.ram, from.address + i, unit), unit);
            for (int i = 0; i < step; i += unit)
                std::memcpy(at(g_machine.ram, to.address + i, unit), words + i / 4, unit);
            from.address += step, to.address += step, bytes -= step;
        } while (turn(bytes >= step));
        if (bytes)
            copyBytes(to, from, bytes);
    }

    namespace abi
    {
        // The calling convention: integers and pointers in a0-a3 then t0-t3, the ninth on in the caller's frame, 8 bytes
        // each; floats in f12 on; v0 or f0 back.
        inline constexpr int kArg[8] = {4, 5, 6, 7, 8, 9, 10, 11};
        inline uint64_t &onStack(int i) { return *reinterpret_cast<uint64_t *>(at(g_machine.ram, g_machine.ctx->r[29].uw[0] + 8 * (i - 8), 8)); }
        template <typename T>
        void put(int &ints, int &floats, T v)
        {
            R5900Context *c = g_machine.ctx;
            if constexpr (std::is_same_v<T, Float>)
                c->fu[12 + floats++] = v.bits;
            else if constexpr (std::is_same_v<T, Double>)
                put<uint64_t>(ints, floats, v.bits);
            else if (ints >= 8)
            {
                if constexpr (requires { v.address; })
                    onStack(ints++) = static_cast<int64_t>(static_cast<int32_t>(v.address));
                else if constexpr (!std::is_same_v<T, Quad>)
                    onStack(ints++) = sizeof(T) == 8 ? static_cast<uint64_t>(v) : static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v)));
            }
            else if constexpr (requires { v.address; })
                c->r[kArg[ints++]].sd[0] = static_cast<int32_t>(v.address);
            else if constexpr (std::is_same_v<T, Quad>)
            {
                c->r[kArg[ints]].ud[0] = v.low;
                c->r[kArg[ints++]].ud[1] = v.high;
            }
            else if constexpr (sizeof(T) == 8)
                c->r[kArg[ints++]].ud[0] = static_cast<uint64_t>(v);
            else
                c->r[kArg[ints++]].sd[0] = static_cast<int32_t>(v);
        }
        template <typename T>
        T take(int &ints, int &floats)
        {
            const R5900Context *c = g_machine.ctx;
            if constexpr (std::is_same_v<T, Float>)
                return Float::raw(c->fu[12 + floats++]);
            else if constexpr (std::is_same_v<T, Double>)
                return Double::raw(take<uint64_t>(ints, floats));
            else
            {
                const uint64_t v = ints < 8 ? c->r[kArg[ints]].ud[0] : onStack(ints);
                ++ints;
                if constexpr (requires(T t) { t.address; })
                    return T(static_cast<uint32_t>(v));
                else
                    return static_cast<T>(v);
            }
        }
        template <typename R>
        R result()
        {
            const R5900Context *c = g_machine.ctx;
            if constexpr (std::is_same_v<R, Float>)
                return Float::raw(c->fu[0]);
            else if constexpr (std::is_same_v<R, Double>)
                return Double::raw(c->r[2].ud[0]);
            else if constexpr (requires(R t) { t.address; })
                return R(c->r[2].uw[0]);
            else
                return static_cast<R>(c->r[2].ud[0]);
        }
        template <typename R>
        void give(R v)
        {
            R5900Context *c = g_machine.ctx;
            if constexpr (std::is_same_v<R, Float>)
                c->fu[0] = v.bits;
            else if constexpr (std::is_same_v<R, Double>)
                c->r[2].ud[0] = v.bits;
            else if constexpr (requires { v.address; })
                c->r[2].sd[0] = static_cast<int32_t>(v.address);
            else if constexpr (sizeof(R) == 8)
                c->r[2].ud[0] = static_cast<uint64_t>(v);
            else
                c->r[2].sd[0] = static_cast<int32_t>(v);
        }
        template <typename R, typename... P>
        void run(R (*body)(P...))
        {
            int ints = 0, floats = 0;
            std::tuple<P...> args{take<P>(ints, floats)...}; // (braces: in order)
            if constexpr (std::is_void_v<R>)
                std::apply(body, args);
            else
                give<R>(std::apply(body, args));
        }
        template <typename R>
        constexpr Result kind()
        {
            return std::is_void_v<R> ? Result::none : std::is_same_v<R, Float> ? Result::f0 : Result::v0;
        }
    }

    template <bool Named, typename R, typename... P>
    R callWith(uint32_t address, P... p)
    {
        constexpr int words = (0 + ... + (std::is_same_v<P, Float> ? 0 : 1)) - 8;
        constexpr int32_t room = words > 0 ? (words * 8 + 15) & ~15 : 0;
        [[maybe_unused]] int ints = 0, floats = 0;
        g_machine.ctx->r[29].sd[0] = g_machine.ctx->r[29].sw[0] - room;
        (abi::put<P>(ints, floats, p), ...);
        callRoutine(address, Named);
        g_machine.ctx->r[29].sd[0] = g_machine.ctx->r[29].sw[0] + room;
        if constexpr (!std::is_void_v<R>)
            return abi::result<R>();
    }
    // A call to an address the program computes (a virtual method, a table's function): its arguments are of any type,
    // a word goes as an int.
    template <typename R, typename... P>
    R callAt(uint32_t address, P... p)
    {
        const auto word = [](auto v) {
            if constexpr (std::is_integral_v<decltype(v)> && sizeof v <= 4)
                return static_cast<int>(v);
            else
                return v;
        };
        return callWith<false, R>(address, word(p)...);
    }

    // A function that takes any arguments after its own (printf).
    template <uint32_t Address, typename Signature>
    struct Variadic;
    template <uint32_t Address, typename R, typename... P>
    struct Variadic<Address, R(P...)>
    {
        static constexpr uint32_t address = Address;

        template <typename... A>
        R operator()(std::type_identity_t<P>... p, A... a) const
        {
            return callAt<R>(Address, p..., a...);
        }
    };

    // A function of the game, called as one: Function<0x228680, void(uint32_t, int)> StartQuickChange.
    template <uint32_t Address, typename Signature>
    struct Function;
    template <uint32_t Address, typename R, typename... P>
    struct Function<Address, R(P...)>
    {
        static constexpr uint32_t address = Address;   // to hand the routine itself to another one

        R operator()(std::type_identity_t<P>... p) const
        {
            return callWith<true, R, P...>(Address, p...);
        }

        // A call one of the port's hooks looks at (runtime/dc_caller.h): it knows it by the address it returns to in the
        // original, and takes from the caller what it `told`.
        struct Told
        {
            uint32_t at, told[2];
            R operator()(std::type_identity_t<P>... p) const
            {
                struct Calling
                {
                    Machine::Level &level;
                    ~Calling() { level.from = 0; }
                } calling{*g_machine.level};
                calling.level.from = at;
                calling.level.told[0] = told[0], calling.level.told[1] = told[1];
                return callWith<true, R, P...>(Address, p...);
            }
        };
        Told from(uint32_t at, uint32_t first = 0, uint32_t second = 0) const { return {at, {first, second}}; }
    };
}

// A member at its own address where the code has no pointer to its object: Member(CObject, position.x, address).
#define Member(T, f, a) DC_MEMBER(T, f, ::dc::decomp::g_machine.ram, a)
#define Element(T, f, a) DC_ELEMENT(T, f, ::dc::decomp::g_machine.ram, a)
// A member of the object at `base`, reached alone: the save record's last ones (their page is not the record's alone).
#define Field(T, f, base)                                                                                              \
    (*::dc::decomp::Pointer<std::remove_reference_t<decltype(std::declval<::dc::decomp::T &>().f)>>(                                  \
        ::dc::decomp::Address(base).address +                                                                          \
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&reinterpret_cast<::dc::decomp::T *>(uintptr_t{0x10000})->f) - 0x10000)))

// The address of a member of the object at `base`, as the game keeps it: AddressOf(self, units[i]) is a Pointer to it.
#define AddressOf(base, f)                                                                                             \
    (::dc::decomp::memberAt(base, [&](auto &itsObject) -> auto & { return itsObject.f; }))

#define DC_FUNCTION(address, symbol, returns, name, parameters)                                                        \
    static returns DC_DECOMP_CAT(dc_body_, address) parameters;                                                        \
    static ::dc::decomp::Routine DC_DECOMP_CAT(dc_routine_entry_, address){                                            \
        address, symbol, ::dc::decomp::Kind::calls, ::dc::decomp::abi::kind<returns>(),                                \
        [](const ::dc::decomp::Call &) { ::dc::decomp::abi::run(&DC_DECOMP_CAT(dc_body_, address)); }, nullptr};       \
    static ::dc::decomp::Add DC_DECOMP_CAT(dc_routine_add_, address){DC_DECOMP_CAT(dc_routine_entry_, address), true}; \
    static returns DC_DECOMP_CAT(dc_body_, address) parameters

// An overlay's function (routine.h, DC_OVERLAY_ROUTINE).
#define DC_OVERLAY_FUNCTION(module, address, symbol, returns, name, parameters)                                                        \
    static returns DC_DECOMP_CAT(dc_body_##module##_, address) parameters;                                                        \
    static ::dc::decomp::Routine DC_DECOMP_CAT(dc_routine_entry_##module##_, address){                                            \
        address, symbol, ::dc::decomp::Kind::calls, ::dc::decomp::abi::kind<returns>(),                                \
        [](const ::dc::decomp::Call &) { ::dc::decomp::abi::run(&DC_DECOMP_CAT(dc_body_##module##_, address)); }, nullptr, nullptr, 0, #module};      \
    static ::dc::decomp::Add DC_DECOMP_CAT(dc_routine_add_##module##_, address){DC_DECOMP_CAT(dc_routine_entry_##module##_, address), true}; \
    static returns DC_DECOMP_CAT(dc_body_##module##_, address) parameters
