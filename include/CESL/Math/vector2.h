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

// <CESL/Math/vector2.h> — 2D vector with dot/cross/length/normalize
#ifndef CESL_MATH_VECTOR2_H_
#define CESL_MATH_VECTOR2_H_

#include <CESL/Config.h>
#include <cmath>
#include <limits>
#include <CESL/String/cppString.h>

namespace CESL {
namespace math {

template <class T = double>
struct Vector2 {
    T x{}, y{};
    constexpr Vector2() = default;
    constexpr Vector2(T x_, T y_) : x(x_), y(y_) {}
    constexpr Vector2 operator+(const Vector2& o) const noexcept { return {x + o.x, y + o.y}; }
    constexpr Vector2 operator-(const Vector2& o) const noexcept { return {x - o.x, y - o.y}; }
    constexpr Vector2 operator*(T s) const noexcept { return {x * s, y * s}; }
    constexpr T dot(const Vector2& o) const noexcept { return x * o.x + y * o.y; }
    constexpr T cross(const Vector2& o) const noexcept { return x * o.y - y * o.x; }
    T length() const noexcept { return std::sqrt(dot(*this)); }
    constexpr T length_squared() const noexcept { return dot(*this); }
    Vector2 normalized() const
    {
        const T len = length();
        if (len <= T{}) throw CESL::Invalid_Operation("math: normalize zero vector");
        return {x / len, y / len};
    }
};

} // namespace math
} // namespace CESL

#endif // CESL_MATH_VECTOR2_H_
