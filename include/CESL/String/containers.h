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

#ifndef CESL_CONTAINERS_H_
#define CESL_CONTAINERS_H_

#include "cppString.h"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace CESL::containers {

// =====================================================================
//  containers — small_buffer-optimised vector and a flat associative map.
//
//  small_vector<T, N> keeps up to N elements inline (no heap allocation)
//  and spills to a std::vector beyond that. flat_map<K, V> stores a sorted
//  vector of pairs (binary search lookup, insertion-order-independent).
// =====================================================================

template <class T, std::size_t N = 8>
class small_vector
{
public:
    using value_type = T;
    using size_type = std::size_t;
    using iterator = T*;
    using const_iterator = const T*;

    small_vector() = default;
    small_vector(std::initializer_list<T> items)
    {
        reserve(items.size());
        for (const T& item : items) push_back(item);
    }
    small_vector(const small_vector& other)
    {
        reserve(other.size());
        for (const T& item : other) push_back(item);
    }
    small_vector(small_vector&& other) noexcept { steal(other); }
    small_vector& operator=(const small_vector& other)
    {
        if (this != &other)
        {
            clear();
            reserve(other.size());
            for (const T& item : other) push_back(item);
        }
        return *this;
    }
    small_vector& operator=(small_vector&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            if (m_heap) delete m_heap;
            steal(other);
        }
        return *this;
    }
    ~small_vector()
    {
        clear();
        if (m_heap) delete m_heap;
    }

    void push_back(const T& value)
    {
        ensure(m_size + 1);
        new (slot(m_size)) T(value);
        ++m_size;
    }
    void push_back(T&& value)
    {
        ensure(m_size + 1);
        new (slot(m_size)) T(std::move(value));
        ++m_size;
    }
    template <class... Args>
    T& emplace_back(Args&&... args)
    {
        ensure(m_size + 1);
        T* p = slot(m_size);
        new (p) T(std::forward<Args>(args)...);
        ++m_size;
        return *p;
    }
    void pop_back()
    {
        if (m_size == 0) throw CESL::Invalid_Operation("containers: pop_back on empty small_vector");
        --m_size;
        slot(m_size)->~T();
    }
    T& at(size_type index)
    {
        if (index >= m_size) throw CESL::Index_Out_Of_Range("containers: small_vector index out of range");
        return *slot(index);
    }
    const T& at(size_type index) const
    {
        if (index >= m_size) throw CESL::Index_Out_Of_Range("containers: small_vector index out of range");
        return *slot(index);
    }
    T& operator[](size_type index) noexcept { return *slot(index); }
    const T& operator[](size_type index) const noexcept { return *slot(index); }
    T& front() { return at(0); }
    const T& front() const { return at(0); }
    T& back() { return at(m_size - 1); }
    const T& back() const { return at(m_size - 1); }

    [[nodiscard]] size_type size() const noexcept { return m_size; }
    [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
    [[nodiscard]] size_type capacity() const noexcept
    { return m_heap ? m_heap->capacity() : N; }
    [[nodiscard]] bool on_heap() const noexcept { return m_heap != nullptr; }
    [[nodiscard]] constexpr static size_type inline_capacity() noexcept { return N; }

    void reserve(size_type count)
    {
        if (count <= capacity()) return;
        std::vector<T> fresh;
        fresh.reserve(count);
        for (size_type i = 0; i < m_size; ++i)
            fresh.push_back(std::move(*slot(i)));
        for (size_type i = 0; i < m_size; ++i)
            slot(i)->~T();
        if (!m_heap) m_heap = new std::vector<T>();
        m_heap->swap(fresh);
    }
    void clear() noexcept
    {
        for (size_type i = m_size; i > 0; --i)
            slot(i - 1)->~T();
        m_size = 0;
    }

    iterator begin() noexcept { return data(); }
    const_iterator begin() const noexcept { return data(); }
    iterator end() noexcept { return data() + m_size; }
    const_iterator end() const noexcept { return data() + m_size; }
    T* data() noexcept { return m_heap ? m_heap->data() : reinterpret_cast<T*>(m_inline); }
    const T* data() const noexcept { return m_heap ? m_heap->data() : reinterpret_cast<const T*>(m_inline); }

private:
    void ensure(size_type needed)
    {
        if (needed <= capacity()) return;
        reserve(needed > capacity() * 2 ? needed : capacity() * 2);
    }
    T* slot(size_type index) noexcept { return data() + index; }
    const T* slot(size_type index) const noexcept { return data() + index; }
    void steal(small_vector& other)
    {
        m_size = other.m_size;
        m_heap = other.m_heap;
        if (!m_heap)
        {
            for (size_type i = 0; i < m_size; ++i)
                new (slot(i)) T(std::move(other.inline_slot(i)));
        }
        other.m_heap = nullptr;
        other.m_size = 0;
    }
    T& inline_slot(size_type i) noexcept { return *reinterpret_cast<T*>(m_inline + i * sizeof(T)); }

    alignas(T) unsigned char m_inline[N * sizeof(T)]{};
    size_type m_size = 0;
    std::vector<T>* m_heap = nullptr;
};

// Sorted key/value store backed by a flat vector. Lookups use binary
// search; insertion keeps the vector sorted (O(n) shift).
template <class K, class V, class Compare = std::less<K>>
class flat_map
{
public:
    using key_type = K;
    using mapped_type = V;
    using value_type = std::pair<K, V>;
    using size_type = std::size_t;

    flat_map() = default;
    flat_map(std::initializer_list<value_type> items)
    {
        for (const value_type& item : items) insert(item.first, item.second);
    }

    bool insert(const K& key, const V& value)
    {
        const auto it = std::lower_bound(m_data.begin(), m_data.end(), key,
            [](const value_type& pair, const K& k) { return Compare{}(pair.first, k); });
        if (it != m_data.end() && !Compare{}(key, it->first))
            return false;
        m_data.insert(it, value_type{key, value});
        return true;
    }
    bool contains(const K& key) const { return find(key) != nullptr; }

    V* find(const K& key)
    {
        const auto it = lower(key);
        return (it != m_data.end() && !Compare{}(key, it->first)) ? &it->second : nullptr;
    }
    const V* find(const K& key) const
    {
        const auto it = lower(key);
        return (it != m_data.end() && !Compare{}(key, it->first)) ? &it->second : nullptr;
    }
    V& at(const K& key)
    {
        V* found = find(key);
        if (!found) throw CESL::Index_Out_Of_Range("containers: flat_map key not found");
        return *found;
    }
    const V& at(const K& key) const
    {
        const V* found = find(key);
        if (!found) throw CESL::Index_Out_Of_Range("containers: flat_map key not found");
        return *found;
    }
    bool erase(const K& key)
    {
        const auto it = lower(key);
        if (it == m_data.end() || Compare{}(key, it->first)) return false;
        m_data.erase(it);
        return true;
    }

    [[nodiscard]] size_type size() const noexcept { return m_data.size(); }
    [[nodiscard]] bool empty() const noexcept { return m_data.empty(); }
    void clear() noexcept { m_data.clear(); }

    [[nodiscard]] const std::vector<value_type>& data() const noexcept { return m_data; }
    auto begin() const noexcept { return m_data.begin(); }
    auto end() const noexcept { return m_data.end(); }

private:
    auto lower(const K& key) const
    {
        return std::lower_bound(m_data.begin(), m_data.end(), key,
            [](const value_type& pair, const K& k) { return Compare{}(pair.first, k); });
    }
    auto lower(const K& key)
    {
        return std::lower_bound(m_data.begin(), m_data.end(), key,
            [](const value_type& pair, const K& k) { return Compare{}(pair.first, k); });
    }
    std::vector<value_type> m_data{};
};

} // namespace CESL::containers

#endif // CESL_CONTAINERS_H_
