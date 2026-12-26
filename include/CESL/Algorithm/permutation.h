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

// <CESL/Algorithm/permutation.h> — permutation generation and next_permutation helpers
#ifndef CESL_ALGORITHM_PERMUTATION_H_
#define CESL_ALGORITHM_PERMUTATION_H_

#include <CESL/Config.h>
#include <algorithm>
#include <vector>
#include <functional>
#include <CESL/String/cppString.h>

namespace CESL {
namespace algorithm {

// Applies a permutation table to a vector (perm[i] is source index of output i).
template <class T>
std::vector<T> apply_permutation(const std::vector<T>& items,
    const std::vector<std::size_t>& perm)
{
    if (perm.size() != items.size())
        throw CESL::Invalid_Argument("permutation: size mismatch");
    std::vector<bool> used(items.size(), false);
    for (std::size_t i = 0; i < perm.size(); ++i)
        if (perm[i] >= items.size() || used[perm[i]])
            throw CESL::Invalid_Argument("permutation: invalid index");
    std::vector<T> out;
    out.reserve(items.size());
    for (std::size_t i = 0; i < perm.size(); ++i)
    { used[perm[i]] = true; out.push_back(items[perm[i]]); }
    return out;
}

// Returns true if the sequence advanced to its next lexicographic permutation.
template <class Range>
bool next_permutation_inplace(Range& r)
{ return std::next_permutation(r.begin(), r.end()); }

template <class Range>
bool prev_permutation_inplace(Range& r)
{ return std::prev_permutation(r.begin(), r.end()); }

// Identity permutation [0, 1, ..., n-1].
inline std::vector<std::size_t> identity_permutation(std::size_t n)
{
    std::vector<std::size_t> p(n);
    for (std::size_t i = 0; i < n; ++i) p[i] = i;
    return p;
}

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_PERMUTATION_H_
