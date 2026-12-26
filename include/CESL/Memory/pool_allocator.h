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

// <CESL/Memory/pool_allocator.h> — fixed-size block pool allocator with free-list reuse
#ifndef CESL_MEMORY_POOL_ALLOCATOR_H_
#define CESL_MEMORY_POOL_ALLOCATOR_H_

#include <CESL/Config.h>
#include <memory>
#include <vector>
#include <cstddef>

namespace CESL {
namespace memory {

class BlockPool {
public:
    explicit BlockPool(std::size_t block_size, std::size_t blocks_per_chunk = 64)
        : m_block_size(std::max<std::size_t>(block_size, sizeof(void*))),
          m_blocks_per_chunk(std::max<std::size_t>(blocks_per_chunk, 1)) {}

    void* acquire()
    {
        if (m_free.empty())
        {
            m_chunks.push_back(std::make_unique<unsigned char[]>(
                m_block_size * m_blocks_per_chunk));
            unsigned char* base = m_chunks.back().get();
            for (std::size_t i = 0; i < m_blocks_per_chunk; ++i)
                m_free.push_back(base + i * m_block_size);
        }
        void* p = m_free.back();
        m_free.pop_back();
        return p;
    }
    void release(void* p) noexcept { if (p) m_free.push_back(static_cast<unsigned char*>(p)); }
    std::size_t block_size() const noexcept { return m_block_size; }
    std::size_t available() const noexcept { return m_free.size(); }

private:
    std::size_t m_block_size, m_blocks_per_chunk;
    std::vector<std::unique_ptr<unsigned char[]>> m_chunks;
    std::vector<unsigned char*> m_free;
};

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_POOL_ALLOCATOR_H_
