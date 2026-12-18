// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef CESL_META_H_
#define CESL_META_H_

#include "cppString.h"

#include <array>
#include <cstddef>
#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>

namespace CESL::meta {

// =====================================================================
//  meta — concept / type-trait helpers and compile-time utilities.
//  Everything is header-only and constexpr-friendly.
// =====================================================================

template <class T>
concept integral = std::is_integral_v<std::remove_cvref_t<T>>;
template <class T>
concept floating = std::is_floating_point_v<std::remove_cvref_t<T>>;
template <class T>
concept arithmetic = std::is_arithmetic_v<std::remove_cvref_t<T>>;
template <class T>
concept character =
    std::is_same_v<std::remove_cvref_t<T>, char> ||
    std::is_same_v<std::remove_cvref_t<T>, wchar_t> ||
    std::is_same_v<std::remove_cvref_t<T>, char8_t> ||
    std::is_same_v<std::remove_cvref_t<T>, char16_t> ||
    std::is_same_v<std::remove_cvref_t<T>, char32_t>;

template <class T>
concept container = requires(T value) {
    { value.begin() } -> std::input_or_output_iterator;
    { value.end() } -> std::input_or_output_iterator;
    { value.size() } -> std::convertible_to<std::size_t>;
};

template <class T>
concept callable = requires(T value) { &T::operator(); } || std::is_function_v<std::remove_pointer_t<T>>;

// ---- type_list -------------------------------------------------------
template <class... Ts>
struct type_list
{
    static constexpr std::size_t size = sizeof...(Ts);
};

template <std::size_t I, class List>
struct type_at;
template <std::size_t I, class T, class... Ts>
struct type_at<I, type_list<T, Ts...>> : type_at<I - 1, type_list<Ts...>> {};
template <class T, class... Ts>
struct type_at<0, type_list<T, Ts...>> { using type = T; };
template <std::size_t I, class List>
using type_at_t = typename type_at<I, List>::type;

template <class T, class List>
struct contains_type;
template <class T, class... Ts>
struct contains_type<T, type_list<Ts...>>
    : std::bool_constant<(std::is_same_v<T, Ts> || ...)> {};
template <class T, class List>
inline constexpr bool contains_type_v = contains_type<T, List>::value;

template <class... Lists>
struct concat;
template <class... As, class... Bs>
struct concat<type_list<As...>, type_list<Bs...>>
{ using type = type_list<As..., Bs...>; };
template <class A, class B, class... Rest>
struct concat<A, B, Rest...> : concat<typename concat<A, B>::type, Rest...> {};
template <class... Lists>
using concat_t = typename concat<Lists...>::type;

// ---- compile-time string --------------------------------------------
template <std::size_t N>
struct fixed_string
{
    char data[N]{};
    constexpr fixed_string(const char (&text)[N])
    { for (std::size_t i = 0; i < N; ++i) data[i] = text[i]; }
    constexpr std::size_t size() const noexcept { return N - 1; }
    constexpr const char* c_str() const noexcept { return data; }
    constexpr bool operator==(const fixed_string& other) const noexcept
    {
        for (std::size_t i = 0; i < N; ++i)
            if (data[i] != other.data[i]) return false;
        return true;
    }
};
template <std::size_t N>
fixed_string(const char (&)[N]) -> fixed_string<N>;

// ---- type-safe index sequence helpers --------------------------------
template <class T, std::size_t... I>
constexpr auto make_array_impl(std::index_sequence<I...>)
{ return std::array<T, sizeof...(I)>{static_cast<T>(I)...}; }

// ---- conditional / utility aliases ----------------------------------
template <bool B, class T = void>
using enable_if_t = std::enable_if_t<B, T>;

template <class T>
constexpr std::remove_cvref_t<T> decay_copy(T&& value)
{ return std::forward<T>(value); }

// ---- numeric helpers -------------------------------------------------
template <class T>
requires arithmetic<T>
constexpr T clamp_value(T value, T low, T high)
{ return value < low ? low : (value > high ? high : value); }

template <class T>
requires arithmetic<T>
constexpr bool in_range(T value, T low, T high)
{ return value >= low && value <= high; }

// Compile-time power (integer exponent).
template <class T>
requires arithmetic<T>
constexpr T pow_int(T base, unsigned exponent)
{
    T result = static_cast<T>(1);
    while (exponent > 0)
    {
        if (exponent & 1u) result *= base;
        base *= base;
        exponent >>= 1;
    }
    return result;
}

} // namespace CESL::meta

#endif // CESL_META_H_
