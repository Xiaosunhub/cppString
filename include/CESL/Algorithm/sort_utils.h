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

// <CESL/Algorithm/sort_utils.h> — sorting wrappers, key-based sorting and sortedness checks
#ifndef CESL_ALGORITHM_SORT_UTILS_H_
#define CESL_ALGORITHM_SORT_UTILS_H_

#include <CESL/Config.h>
#include <algorithm>
#include <vector>
#include <functional>
#include <ranges>

namespace CESL {
namespace algorithm {

template <class Range, class Key = std::identity>
auto sorted_copy(const Range& input, Key key = {})
{
    using T = std::ranges::range_value_t<Range>;
    std::vector<T> out(std::ranges::begin(input), std::ranges::end(input));
    std::ranges::sort(out, {}, key);
    return out;
}

template <class Range, class Key = std::identity>
bool is_sorted_by(const Range& input, Key key = {})
{ return std::ranges::is_sorted(input, {}, key); }

template <class Range, class T>
auto lower_bound_value(const Range& sorted, const T& value)
{ return std::ranges::lower_bound(sorted, value); }

template <class Range, class T>
bool binary_search_value(const Range& sorted, const T& value)
{ return std::ranges::binary_search(sorted, value); }

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_SORT_UTILS_H_
