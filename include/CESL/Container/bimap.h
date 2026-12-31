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

// <CESL/Container/bimap.h> — bidirectional one-to-one map (left <-> right)
#ifndef CESL_CONTAINER_BIMAP_H_
#define CESL_CONTAINER_BIMAP_H_

#include <CESL/Config.h>
#include <unordered_map>
#include <cstddef>
#include <utility>

namespace CESL {
namespace containers {

// Maintains a strict one-to-one correspondence between Left and Right values.
// Inserting a pair whose left or right side already exists removes the old
// association first, keeping the bijection invariant at all times.
template <class Left, class Right,
          class HashL = std::hash<Left>, class HashR = std::hash<Right>>
class bimap {
public:
    using left_map = std::unordered_map<Left, Right, HashL>;
    using right_map = std::unordered_map<Right, Left, HashR>;

    bimap() = default;

    // Associates l with r, dropping any previous pair that used l or r.
    void insert(const Left& l, const Right& r)
    {
        auto lit = m_left.find(l);
        if (lit != m_left.end())
        {
            m_right.erase(lit->second);
            m_left.erase(lit);
        }
        auto rit = m_right.find(r);
        if (rit != m_right.end())
        {
            m_left.erase(rit->second);
            m_right.erase(rit);
        }
        m_left.emplace(l, r);
        m_right.emplace(r, l);
    }

    // Returns nullptr when l has no association.
    const Right* right_of(const Left& l) const
    {
        auto it = m_left.find(l);
        return it == m_left.end() ? nullptr : &it->second;
    }

    // Returns nullptr when r has no association.
    const Left* left_of(const Right& r) const
    {
        auto it = m_right.find(r);
        return it == m_right.end() ? nullptr : &it->second;
    }

    bool contains_left(const Left& l) const { return m_left.count(l) != 0; }
    bool contains_right(const Right& r) const { return m_right.count(r) != 0; }

    bool erase_left(const Left& l)
    {
        auto it = m_left.find(l);
        if (it == m_left.end()) return false;
        m_right.erase(it->second);
        m_left.erase(it);
        return true;
    }

    bool erase_right(const Right& r)
    {
        auto it = m_right.find(r);
        if (it == m_right.end()) return false;
        m_left.erase(it->second);
        m_right.erase(it);
        return true;
    }

    std::size_t size() const noexcept { return m_left.size(); }
    bool empty() const noexcept { return m_left.empty(); }
    void clear() noexcept { m_left.clear(); m_right.clear(); }

    const left_map& left() const noexcept { return m_left; }
    const right_map& right() const noexcept { return m_right; }

private:
    left_map m_left;
    right_map m_right;
};

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_BIMAP_H_
