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

// <CESL/Utility/bit_utils.h> — bit manipulation: popcount, ctz/clz, rotate, bit test
#ifndef CESL_UTILITY_BIT_UTILS_H_
#define CESL_UTILITY_BIT_UTILS_H_

#include <CESL/Config.h>
#include <bit>
#include <cstdint>
#include <type_traits>

namespace CESL {
namespace utility {

template <class T>
requires std::is_unsigned_v<T>
constexpr int popcount(T v) noexcept { return std::popcount(v); }

template <class T>
requires std::is_unsigned_v<T>
constexpr int count_trailing_zeros(T v) noexcept
{ return v == 0 ? static_cast<int>(sizeof(T) * 8) : std::countr_zero(v); }

template <class T>
requires std::is_unsigned_v<T>
constexpr int count_leading_zeros(T v) noexcept
{ return v == 0 ? static_cast<int>(sizeof(T) * 8) : std::countl_zero(v); }

template <class T>
requires std::is_unsigned_v<T>
constexpr T rotate_left(T v, int shift) noexcept
{ return std::rotl(v, shift); }

template <class T>
requires std::is_unsigned_v<T>
constexpr bool test_bit(T v, unsigned index) noexcept
{ return index < sizeof(T) * 8 && ((v >> index) & T{1}) != 0; }

template <class T>
requires std::is_unsigned_v<T>
constexpr bool is_power_of_two_bits(T v) noexcept { return v != 0 && (v & (v - 1)) == 0; }

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_BIT_UTILS_H_
