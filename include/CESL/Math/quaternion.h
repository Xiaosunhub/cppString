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

// <CESL/Math/quaternion.h> — quaternion arithmetic, conjugate, norm and rotation
#ifndef CESL_MATH_QUATERNION_H_
#define CESL_MATH_QUATERNION_H_

#include <CESL/Math/vector3.h>
#include <cmath>
#include <CESL/String/cppString.h>

namespace CESL {
namespace math {

template <class T = double>
struct Quaternion {
    T w{1}, x{}, y{}, z{};
    constexpr Quaternion() = default;
    constexpr Quaternion(T w_, T x_, T y_, T z_) : w(w_), x(x_), y(y_), z(z_) {}
    constexpr Quaternion operator*(const Quaternion& q) const noexcept
    {
        return {w * q.w - x * q.x - y * q.y - z * q.z,
                w * q.x + x * q.w + y * q.z - z * q.y,
                w * q.y - x * q.z + y * q.w + z * q.x,
                w * q.z + x * q.y - y * q.x + z * q.w};
    }
    constexpr Quaternion conjugate() const noexcept { return {w, -x, -y, -z}; }
    constexpr T norm_squared() const noexcept { return w*w + x*x + y*y + z*z; }
    T norm() const noexcept { return std::sqrt(norm_squared()); }
    Quaternion normalized() const
    {
        const T n = norm();
        if (n <= T{}) throw CESL::Invalid_Operation("math: zero quaternion");
        return {w / n, x / n, y / n, z / n};
    }
    Vector3<T> rotate(const Vector3<T>& v) const
    {
        const Quaternion p{T{0}, v.x, v.y, v.z};
        const Quaternion r = (*this) * p * conjugate();
        return {r.x, r.y, r.z};
    }
    static Quaternion from_axis_angle(const Vector3<T>& axis, T angle_rad)
    {
        const Vector3<T> n = axis.normalized();
        const T half = angle_rad / T{2};
        const T s = std::sin(half);
        return {std::cos(half), n.x * s, n.y * s, n.z * s};
    }
};

} // namespace math
} // namespace CESL

#endif // CESL_MATH_QUATERNION_H_
