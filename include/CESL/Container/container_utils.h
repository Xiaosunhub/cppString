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

// <CESL/Container/container_utils.h> — generic container algorithms: erase_if, contains, unique_sorted
#ifndef CESL_CONTAINER_CONTAINER_UTILS_H_
#define CESL_CONTAINER_CONTAINER_UTILS_H_

#include <CESL/Config.h>
#include <algorithm>
#include <iterator>
#include <vector>
#include <ranges>

namespace CESL {
namespace containers {

template <class Container, class Predicate>
std::size_t erase_if(Container& c, Predicate&& pred)
{
    const auto before = c.size();
    for (auto it = c.begin(); it != c.end(); )
    {
        if (pred(*it)) it = c.erase(it);
        else ++it;
    }
    return before - c.size();
}

template <class Container, class T>
bool contains(const Container& c, const T& value)
{
    return std::find(c.begin(), c.end(), value) != c.end();
}

template <class Container>
auto unique_sorted(Container c)
{
    std::sort(c.begin(), c.end());
    c.erase(std::unique(c.begin(), c.end()), c.end());
    return c;
}

template <class Range>
auto to_vector(Range&& range)
{
    using T = std::decay_t<std::ranges::range_value_t<Range>>;
    return std::vector<T>(std::ranges::begin(range), std::ranges::end(range));
}

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_CONTAINER_UTILS_H_
