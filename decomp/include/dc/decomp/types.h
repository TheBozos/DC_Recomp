// Dark Cloud decompilation: what the members of the game's records are (records.h, world.h): the PS2's floats, and pointers
// as the game keeps them.
#pragma once

#include "dc/decomp/guest.h"
#include "dc/decomp/ps2float.h"
#include "dc/decomp/texts.h"

#include <compare>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace dc::decomp
{
    // A float with the PS2's arithmetic (ps2float.h): the FPU's add and sub truncate, there is no infinity or NaN.
    struct Float
    {
        uint32_t bits = 0;

        constexpr Float() = default;
        constexpr Float(float f) : bits(__builtin_bit_cast(uint32_t, f)) {}
        constexpr Float(double f) : Float(static_cast<float>(f)) {}
        Float(int i) : bits(bozo::ps2f::fromInt(static_cast<uint32_t>(i))) {}
        static constexpr Float raw(uint32_t b)
        {
            Float f;
            f.bits = b;
            return f;
        }
        constexpr explicit operator float() const { return __builtin_bit_cast(float, bits); }
        explicit operator int() const { return static_cast<int>(bozo::ps2f::toInt(bits)); }

        friend Float operator+(Float a, Float b) { return ps2::add(float(a), float(b)); }
        friend Float operator-(Float a, Float b) { return ps2::sub(float(a), float(b)); }
        friend Float operator*(Float a, Float b) { return ps2::mul(float(a), float(b)); }
        friend Float operator/(Float a, Float b) { return ps2::div(float(a), float(b)); }
        friend Float operator-(Float a) { return raw(a.bits ^ 0x80000000u); }
        Float &operator+=(Float b) { return *this = *this + b; }
        Float &operator-=(Float b) { return *this = *this - b; }
        Float &operator*=(Float b) { return *this = *this * b; }
        Float &operator/=(Float b) { return *this = *this / b; }
        friend bool operator==(Float a, Float b) { return bozo::ps2f::eq(a.bits, b.bits); }
        friend bool operator!=(Float a, Float b) { return !bozo::ps2f::eq(a.bits, b.bits); }
        friend bool operator<(Float a, Float b) { return bozo::ps2f::lt(a.bits, b.bits); }
        friend bool operator<=(Float a, Float b) { return bozo::ps2f::le(a.bits, b.bits); }
        friend bool operator>(Float a, Float b) { return bozo::ps2f::lt(b.bits, a.bits); }
        friend bool operator>=(Float a, Float b) { return bozo::ps2f::le(b.bits, a.bits); }
    };

    // A double, which the EE has no unit for: the operators call the game's own library routines (dpadd, dpmul...;
    // functions.h), as its compiler did. A Float next to a Double is taken as one.
    struct Double
    {
        uint64_t bits = 0;

        constexpr Double() = default;
        constexpr Double(double d) : bits(__builtin_bit_cast(uint64_t, d)) {}
        Double(Float f);
        Double(float f) : Double(Float(f)) {}
        explicit Double(int i);
        static constexpr Double raw(uint64_t b)
        {
            Double d;
            d.bits = b;
            return d;
        }
        explicit operator Float() const;
        explicit operator int() const;
    };

    // A pointer as the game keeps one: a 32-bit address in its memory, typed.
    template <typename T>
    struct Pointer
    {
        uint32_t address = 0;

        constexpr Pointer() = default;
        constexpr Pointer(std::nullptr_t) {}
        constexpr explicit Pointer(uint32_t a) : address(a) {}
        T *get() const { return reinterpret_cast<T *>(at(g_machine.ram, address, sizeof(T))); }
        T *operator->() const { return get(); }
        T &operator*() const { return *get(); }
        T &operator[](int i) const { return *(*this + i); }
        constexpr explicit operator bool() const { return address != 0; }
        friend constexpr Pointer operator+(Pointer p, int n) { return Pointer(p.address + static_cast<uint32_t>(n) * size()); }
        friend constexpr Pointer operator-(Pointer p, int n) { return Pointer(p.address - static_cast<uint32_t>(n) * size()); }
        Pointer &operator++() { return *this = *this + 1; }
        Pointer &operator--() { return *this = *this - 1; }
        Pointer operator++(int) { return std::exchange(*this, *this + 1); }
        Pointer operator--(int) { return std::exchange(*this, *this - 1); }
        Pointer &operator+=(int n) { return *this = *this + n; }
        Pointer &operator-=(int n) { return *this = *this - n; }
        friend constexpr auto operator<=>(Pointer, Pointer) = default;
        template <typename U>
        constexpr Pointer<U> as() const { return Pointer<U>(address); }

    private:
        static constexpr uint32_t size() { return sizeof(T); }
    };

    // A function's address argument: a Pointer of any type, or an address as the game keeps one.
    struct Address
    {
        uint32_t address = 0;

        constexpr Address() = default;
        constexpr Address(uint32_t a) : address(a) {}
        constexpr Address(int a) : address(static_cast<uint32_t>(a)) {}
        constexpr Address(std::nullptr_t) {}
        // One of the game's texts (texts.h).
        consteval Address(const char *text, const char *file = __builtin_FILE()) : address(textAddress(text, file)) {}
        template <typename T>
        constexpr Address(Pointer<T> p) : address(p.address) {}
    };

    template <bool Named, typename R, typename... P>
    R callWith(uint32_t address, P... p); // (game.h)

    // A member of an object's table of virtual methods: the routine's address, called as the method it is:
    // object->vtable->setPositionPtr(object, position).
    template <typename Signature>
    struct Method;
    template <typename R, typename... P>
    struct Method<R(P...)>
    {
        uint32_t address;

        operator uint32_t() const { return address; }
        R operator()(std::type_identity_t<P>... p) const { return callWith<false, R, P...>(address, p...); }
    };
}
