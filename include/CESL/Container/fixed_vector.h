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

// <CESL/Container/fixed_vector.h> — stack-allocated fixed-capacity vector with bounds checking
#ifndef CESL_CONTAINER_FIXED_VECTOR_H_
#define CESL_CONTAINER_FIXED_VECTOR_H_

#include <CESL/Config.h>
#include <array>
#include <algorithm>
#include <stdexcept>
#include <cstddef>
#include <initializer_list>
#include <CESL/String/cppString.h>

namespace CESL {
namespace containers {

template <class T, std::size_t Capacity>
class fixed_vector {
public:
    using value_type = T;
    using size_type = std::size_t;
    static constexpr size_type capacity() noexcept { return Capacity; }

    fixed_vector() = default;
    fixed_vector(std::initializer_list<T> items)
    {
        for (const auto& v : items) push_back(v);
    }

    void push_back(const T& value)
    {
        if (m_size >= Capacity)
            throw CESL::Invalid_Argument("fixed_vector: capacity exceeded");
        m_data[m_size++] = value;
    }
    void push_back(T&& value)
    {
        if (m_size >= Capacity)
            throw CESL::Invalid_Argument("fixed_vector: capacity exceeded");
        m_data[m_size++] = std::move(value);
    }
    T& back() { check_not_empty(); return m_data[m_size - 1]; }
    const T& back() const { check_not_empty(); return m_data[m_size - 1]; }
    void pop_back() { check_not_empty(); --m_size; }
    T& operator[](size_type i) noexcept { return m_data[i]; }
    const T& operator[](size_type i) const noexcept { return m_data[i]; }
    T& at(size_type i)
    {
        if (i >= m_size) throw CESL::Index_Out_Of_Range("fixed_vector: index out of range");
        return m_data[i];
    }
    const T& at(size_type i) const
    {
        if (i >= m_size) throw CESL::Index_Out_Of_Range("fixed_vector: index out of range");
        return m_data[i];
    }
    size_type size() const noexcept { return m_size; }
    bool empty() const noexcept { return m_size == 0; }
    bool full() const noexcept { return m_size == Capacity; }
    void clear() noexcept { m_size = 0; }
    T* data() noexcept { return m_data.data(); }
    const T* data() const noexcept { return m_data.data(); }
    T* begin() noexcept { return m_data.data(); }
    T* end() noexcept { return m_data.data() + m_size; }
    const T* begin() const noexcept { return m_data.data(); }
    const T* end() const noexcept { return m_data.data() + m_size; }

private:
    void check_not_empty() const
    {
        if (m_size == 0) throw CESL::Invalid_Operation("fixed_vector: empty");
    }
    std::array<T, Capacity> m_data{};
    size_type m_size = 0;
};

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_FIXED_VECTOR_H_
