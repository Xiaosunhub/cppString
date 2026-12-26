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

// <CESL/Algorithm/search_utils.h> — search facade reusing CESL/Algorithm/algorithm.h
#ifndef CESL_ALGORITHM_SEARCH_UTILS_H_
#define CESL_ALGORITHM_SEARCH_UTILS_H_

#include <CESL/Algorithm/algorithm.h>
#include <algorithm>
#include <cstddef>

namespace CESL {
namespace algorithm {

// Finds the first index satisfying pred, or -1 when absent.
template <class Range, class Predicate>
std::ptrdiff_t find_index_if(const Range& range, Predicate&& pred)
{
    std::ptrdiff_t i = 0;
    for (auto&& item : range)
    {
        if (pred(item)) return i;
        ++i;
    }
    return -1;
}

template <class Range, class T>
std::ptrdiff_t find_index(const Range& range, const T& value)
{ return find_index_if(range, [&](const auto& x) { return x == value; }); }

// Counts occurrences of value in a range.
template <class Range, class T>
std::size_t count_value(const Range& range, const T& value)
{ return static_cast<std::size_t>(std::count(range.begin(), range.end(), value)); }

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_SEARCH_UTILS_H_
