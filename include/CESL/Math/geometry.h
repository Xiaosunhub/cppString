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

// <CESL/Math/geometry.h> — 2D geometry: polygon area, point-segment distance, bounding box
#ifndef CESL_MATH_GEOMETRY_H_
#define CESL_MATH_GEOMETRY_H_

#include <CESL/Math/vector2.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace CESL {
namespace math {

template <class T = double>
T polygon_area_signed(const std::vector<Vector2<T>>& pts) noexcept
{
    T area = T{};
    for (std::size_t i = 0; i < pts.size(); ++i)
    {
        const auto& a = pts[i];
        const auto& b = pts[(i + 1) % pts.size()];
        area += a.cross(b);
    }
    return area / T{2};
}

template <class T = double>
T polygon_area(const std::vector<Vector2<T>>& pts) noexcept
{ return std::abs(polygon_area_signed(pts)); }

template <class T = double>
T point_segment_distance(const Vector2<T>& p, const Vector2<T>& a, const Vector2<T>& b)
{
    const Vector2<T> ab = b - a;
    const T len2 = ab.length_squared();
    if (len2 <= T{}) return (p - a).length();
    T t = (p - a).dot(ab) / len2;
    t = std::clamp(t, T{0}, T{1});
    return (p - (a + ab * t)).length();
}

template <class T = double>
bool point_in_rect(const Vector2<T>& p, const Vector2<T>& lo, const Vector2<T>& hi) noexcept
{ return p.x >= lo.x && p.x <= hi.x && p.y >= lo.y && p.y <= hi.y; }

} // namespace math
} // namespace CESL

#endif // CESL_MATH_GEOMETRY_H_
