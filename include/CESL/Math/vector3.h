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

// <CESL/Math/vector3.h> — 3D vector with dot/cross/length/normalize
#ifndef CESL_MATH_VECTOR3_H_
#define CESL_MATH_VECTOR3_H_

#include <CESL/Config.h>
#include <cmath>
#include <CESL/String/cppString.h>

namespace CESL {
namespace math {

template <class T = double>
struct Vector3 {
    T x{}, y{}, z{};
    constexpr Vector3() = default;
    constexpr Vector3(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}
    constexpr Vector3 operator+(const Vector3& o) const noexcept
    { return {x + o.x, y + o.y, z + o.z}; }
    constexpr Vector3 operator-(const Vector3& o) const noexcept
    { return {x - o.x, y - o.y, z - o.z}; }
    constexpr Vector3 operator*(T s) const noexcept { return {x * s, y * s, z * s}; }
    constexpr T dot(const Vector3& o) const noexcept
    { return x * o.x + y * o.y + z * o.z; }
    constexpr Vector3 cross(const Vector3& o) const noexcept
    { return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x}; }
    T length() const noexcept { return std::sqrt(dot(*this)); }
    constexpr T length_squared() const noexcept { return dot(*this); }
    Vector3 normalized() const
    {
        const T len = length();
        if (len <= T{}) throw CESL::Invalid_Operation("math: normalize zero vector");
        return {x / len, y / len, z / len};
    }
};

} // namespace math
} // namespace CESL

#endif // CESL_MATH_VECTOR3_H_
