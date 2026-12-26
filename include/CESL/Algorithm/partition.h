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

// <CESL/Algorithm/partition.h> — partition helpers returning split indices and ranges
#ifndef CESL_ALGORITHM_PARTITION_H_
#define CESL_ALGORITHM_PARTITION_H_

#include <CESL/Config.h>
#include <algorithm>
#include <vector>
#include <utility>

namespace CESL {
namespace algorithm {

// Splits elements by predicate, preserving relative order within each group.
template <class Range, class Predicate>
auto stable_partition_copy(const Range& input, Predicate&& pred)
{
    using T = std::ranges::range_value_t<Range>;
    std::vector<T> yes, no;
    for (auto&& item : input)
        (pred(item) ? yes : no).push_back(item);
    return std::make_pair(std::move(yes), std::move(no));
}

template <class Range, class Predicate>
std::size_t partition_count(Range& input, Predicate&& pred)
{
    auto mid = std::stable_partition(input.begin(), input.end(),
        std::forward<Predicate>(pred));
    return static_cast<std::size_t>(std::distance(input.begin(), mid));
}

template <class Range, class Predicate>
bool all_of_value(const Range& input, Predicate&& pred)
{ return std::all_of(input.begin(), input.end(), std::forward<Predicate>(pred)); }

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_PARTITION_H_
