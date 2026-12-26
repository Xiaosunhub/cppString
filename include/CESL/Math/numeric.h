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

// <CESL/Math/numeric.h> — numeric helpers: almost_equal, lerp, degrees/radians
#ifndef CESL_MATH_NUMERIC_H_
#define CESL_MATH_NUMERIC_H_

#include <CESL/Config.h>
#include <cmath>
#include <limits>
#include <type_traits>

namespace CESL {
namespace math {

template <class T>
bool almost_equal(T a, T b,
    T epsilon = static_cast<T>(1e-9))
{
    if constexpr (std::is_floating_point_v<T>)
        return std::abs(a - b) <= epsilon * (T{1} + std::max(std::abs(a), std::abs(b)));
    else return a == b;
}

template <class T>
constexpr T lerp(T a, T b, T t) noexcept { return a + (b - a) * t; }

template <class T>
constexpr T to_radians(T degrees) noexcept
{ return degrees * static_cast<T>(3.14159265358979323846) / T{180}; }

template <class T>
constexpr T to_degrees(T radians) noexcept
{ return radians * T{180} / static_cast<T>(3.14159265358979323846); }

} // namespace math
} // namespace CESL

#endif // CESL_MATH_NUMERIC_H_
