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

// <CESL/Container/small_vector.h> — small_vector facade with inline storage (reuses containers.h)
#ifndef CESL_CONTAINER_SMALL_VECTOR_H_
#define CESL_CONTAINER_SMALL_VECTOR_H_

#include <CESL/Container/containers.h>

namespace CESL {
namespace containers {

using CESL::containers::small_vector;

// Builds a small_vector from a range with inline capacity N.
template <std::size_t N, class Range>
auto make_small_vector(const Range& range)
{
    small_vector<std::ranges::range_value_t<Range>, N> out;
    for (auto&& item : range) out.push_back(item);
    return out;
}

template <class T, std::size_t N>
bool all_equal(const small_vector<T, N>& vec, const T& value)
{
    return std::all_of(vec.begin(), vec.end(),
        [&](const T& item) { return item == value; });
}

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_SMALL_VECTOR_H_
