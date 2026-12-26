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

// <CESL/Algorithm/algorithm_utils.h> — miscellaneous algorithms: unique, iota, transform_if, accumulate
#ifndef CESL_ALGORITHM_ALGORITHM_UTILS_H_
#define CESL_ALGORITHM_ALGORITHM_UTILS_H_

#include <CESL/Config.h>
#include <algorithm>
#include <numeric>
#include <vector>
#include <iterator>
#include <ranges>
#include <functional>

namespace CESL {
namespace algorithm {

template <class Range>
auto unique_copy_sorted(const Range& input)
{
    using T = std::ranges::range_value_t<Range>;
    std::vector<T> out(std::ranges::begin(input), std::ranges::end(input));
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}

template <class Range, class Predicate, class Transform>
auto transform_if(const Range& input, Predicate&& pred, Transform&& fn)
{
    using T = std::decay_t<std::invoke_result_t<Transform,
        decltype(*std::ranges::begin(input))>>;
    std::vector<T> out;
    for (auto&& item : input)
        if (pred(item)) out.push_back(fn(item));
    return out;
}

template <class Range, class T>
T sum(const Range& input, T init = T{})
{ return std::accumulate(input.begin(), input.end(), init); }

template <class T>
std::vector<T> iota_vector(std::size_t n, T start = T{})
{
    std::vector<T> out(n);
    std::iota(out.begin(), out.end(), start);
    return out;
}

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_ALGORITHM_UTILS_H_
