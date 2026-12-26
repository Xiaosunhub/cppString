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

// <CESL/Memory/allocator.h> — counting allocator wrapper for allocation auditing
#ifndef CESL_MEMORY_ALLOCATOR_H_
#define CESL_MEMORY_ALLOCATOR_H_

#include <CESL/Config.h>
#include <memory>
#include <cstddef>
#include <limits>
#include <new>

namespace CESL {
namespace memory {

// Wraps std::allocator<T> and tracks allocations/deallocations and bytes.
template <class T>
class counting_allocator {
public:
    using value_type = T;
    using propagate_on_container_move_assignment = std::true_type;
    using is_always_equal = std::false_type;

    counting_allocator() = default;
    explicit counting_allocator(std::shared_ptr<std::size_t> counter) noexcept
        : m_counter(std::move(counter)) {}

    template <class U>
    counting_allocator(const counting_allocator<U>& other) noexcept
        : m_counter(other.stats()) {}

    T* allocate(std::size_t n)
    {
        if (n > std::numeric_limits<std::size_t>::max() / sizeof(T))
            throw std::bad_array_new_length();
        T* p = std::allocator<T>{}.allocate(n);
        if (m_counter) *m_counter += n * sizeof(T);
        return p;
    }
    void deallocate(T* p, std::size_t n) noexcept
    {
        if (m_counter) *m_counter -= n * sizeof(T);
        std::allocator<T>{}.deallocate(p, n);
    }
    std::shared_ptr<std::size_t> stats() const noexcept { return m_counter; }

    template <class U>
    bool operator==(const counting_allocator<U>& o) const noexcept
    { return m_counter == o.stats(); }

private:
    std::shared_ptr<std::size_t> m_counter = std::make_shared<std::size_t>(0);
};

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_ALLOCATOR_H_
