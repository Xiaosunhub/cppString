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

// <CESL/Math/math_utils.h> — misc math helpers: clamp, sign, smoothstep, is_finite
#ifndef CESL_MATH_MATH_UTILS_H_
#define CESL_MATH_MATH_UTILS_H_

#include <CESL/Config.h>
#include <algorithm>
#include <cmath>
#include <type_traits>
#include <CESL/String/cppString.h>

namespace CESL {
namespace math {

template <class T>
constexpr T clamp(T v, T lo, T hi)
{
    if (lo > hi) throw CESL::Invalid_Argument("math: lo > hi");
    return std::clamp(v, lo, hi);
}

template <class T>
constexpr int sign(T v) noexcept { return (v > T{}) - (v < T{}); }

template <class T>
T smoothstep(T edge0, T edge1, T x)
{
    if (edge0 >= edge1) throw CESL::Invalid_Argument("math: invalid smoothstep range");
    const T t = clamp((x - edge0) / (edge1 - edge0), T{0}, T{1});
    return t * t * (T{3} - T{2} * t);
}

template <class T>
bool is_finite(T v) noexcept
{ return std::isfinite(v); }

} // namespace math
} // namespace CESL

#endif // CESL_MATH_MATH_UTILS_H_
