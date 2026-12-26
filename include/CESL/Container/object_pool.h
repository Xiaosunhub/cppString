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

// <CESL/Container/object_pool.h> — fixed-block object pool reusing destroyed slots
#ifndef CESL_CONTAINER_OBJECT_POOL_H_
#define CESL_CONTAINER_OBJECT_POOL_H_

#include <CESL/Config.h>
#include <memory>
#include <vector>
#include <cstddef>
#include <new>
#include <CESL/String/cppString.h>

namespace CESL {
namespace containers {

template <class T>
class object_pool {
public:
    explicit object_pool(std::size_t block_size = 16)
        : m_block_size(block_size ? block_size : 1)
    {
        if (block_size == 0)
            throw CESL::Invalid_Argument("object_pool: block size must be positive");
    }

    template <class... Args>
    T* acquire(Args&&... args)
    {
        if (m_free.empty()) grow();
        T* slot = m_free.back();
        m_free.pop_back();
        ::new (static_cast<void*>(slot)) T(std::forward<Args>(args)...);
        return slot;
    }

    void release(T* ptr) noexcept
    {
        if (!ptr) return;
        ptr->~T();
        m_free.push_back(ptr);
    }

    std::size_t capacity() const noexcept { return m_blocks.size() * m_block_size; }
    std::size_t available() const noexcept { return m_free.size(); }

private:
    void grow()
    {
        m_blocks.emplace_back(std::make_unique<T[]>(m_block_size));
        T* base = m_blocks.back().get();
        for (std::size_t i = 0; i < m_block_size; ++i)
            m_free.push_back(base + i);
    }
    std::size_t m_block_size;
    std::vector<std::unique_ptr<T[]>> m_blocks;
    std::vector<T*> m_free;
};

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_OBJECT_POOL_H_
