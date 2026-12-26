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

// <CESL/Container/lru_cache.h> — fixed-capacity least-recently-used cache
#ifndef CESL_CONTAINER_LRU_CACHE_H_
#define CESL_CONTAINER_LRU_CACHE_H_

#include <CESL/Config.h>
#include <list>
#include <unordered_map>
#include <utility>
#include <cstddef>
#include <CESL/String/cppString.h>

namespace CESL {
namespace containers {

template <class Key, class Value, class Hash = std::hash<Key>>
class lru_cache {
public:
    using entry = std::pair<Key, Value>;
    explicit lru_cache(std::size_t capacity) : m_capacity(capacity)
    {
        if (capacity == 0)
            throw CESL::Invalid_Argument("lru_cache: capacity must be positive");
    }

    bool get(const Key& key, Value& out)
    {
        auto it = m_map.find(key);
        if (it == m_map.end()) return false;
        m_items.splice(m_items.begin(), m_items, it->second);
        out = it->second->second;
        return true;
    }

    void put(const Key& key, Value value)
    {
        auto it = m_map.find(key);
        if (it != m_map.end())
        {
            it->second->second = std::move(value);
            m_items.splice(m_items.begin(), m_items, it->second);
            return;
        }
        if (m_items.size() >= m_capacity)
        {
            m_map.erase(m_items.back().first);
            m_items.pop_back();
        }
        m_items.emplace_front(key, std::move(value));
        m_map.emplace(key, m_items.begin());
    }

    bool contains(const Key& key) const noexcept { return m_map.find(key) != m_map.end(); }
    bool erase(const Key& key)
    {
        auto it = m_map.find(key);
        if (it == m_map.end()) return false;
        m_items.erase(it->second);
        m_map.erase(it);
        return true;
    }
    std::size_t size() const noexcept { return m_items.size(); }
    std::size_t capacity() const noexcept { return m_capacity; }
    void clear() noexcept { m_items.clear(); m_map.clear(); }

private:
    std::size_t m_capacity;
    std::list<entry> m_items;
    std::unordered_map<Key, typename std::list<entry>::iterator, Hash> m_map;
};

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_LRU_CACHE_H_
