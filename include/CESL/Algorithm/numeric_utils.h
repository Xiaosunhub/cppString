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

// <CESL/Algorithm/numeric_utils.h> — numeric helpers: gcd/lcm, clamp, pow_int, digit_sum
#ifndef CESL_ALGORITHM_NUMERIC_UTILS_H_
#define CESL_ALGORITHM_NUMERIC_UTILS_H_

#include <CESL/Config.h>
#include <numeric>
#include <algorithm>
#include <type_traits>
#include <CESL/String/cppString.h>

namespace CESL {
namespace algorithm {

template <class T>
requires std::is_integral_v<T>
constexpr T gcd_value(T a, T b) noexcept
{ return std::gcd(a, b); }

template <class T>
requires std::is_integral_v<T>
constexpr T lcm_value(T a, T b)
{ return std::lcm(a, b); }

template <class T>
constexpr T clamp_value(T value, T low, T high)
{
    if (low > high) throw CESL::Invalid_Argument("numeric_utils: low > high");
    return std::clamp(value, low, high);
}

template <class T>
requires std::is_integral_v<T>
constexpr T pow_int(T base, unsigned exponent) noexcept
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

template <class T>
requires std::is_integral_v<T>
constexpr unsigned digit_sum(T value, unsigned base = 10)
{
    if (base < 2 || base > 36) throw CESL::Invalid_Argument("numeric_utils: bad base");
    unsigned long long n = value < 0
        ? static_cast<unsigned long long>(-(value + 1)) + 1ULL
        : static_cast<unsigned long long>(value);
    unsigned sum = 0;
    while (n > 0) { sum += static_cast<unsigned>(n % base); n /= base; }
    return sum;
}

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_NUMERIC_UTILS_H_
