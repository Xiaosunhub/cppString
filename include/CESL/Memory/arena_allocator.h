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

// <CESL/Memory/arena_allocator.h> — linear bump allocator with reset and chunk growth
#ifndef CESL_MEMORY_ARENA_ALLOCATOR_H_
#define CESL_MEMORY_ARENA_ALLOCATOR_H_

#include <CESL/Config.h>
#include <memory>
#include <vector>
#include <cstddef>
#include <algorithm>
#include <CESL/String/cppString.h>

namespace CESL {
namespace memory {

class Arena {
public:
    explicit Arena(std::size_t chunk_size = 65536)
        : m_chunk_size(std::max<std::size_t>(chunk_size, 16)) {}

    void* allocate(std::size_t bytes, std::size_t alignment = alignof(std::max_align_t))
    {
        if (bytes == 0) bytes = 1;
        if (alignment == 0 || (alignment & (alignment - 1)) != 0)
            throw CESL::Invalid_Argument("arena: invalid alignment");
        std::size_t aligned = (m_offset + alignment - 1) & ~(alignment - 1);
        if (m_chunks.empty() || aligned + bytes > m_chunks.back().size)
        {
            const std::size_t need = std::max(m_chunk_size, aligned + bytes);
            m_chunks.push_back(Chunk{std::make_unique<unsigned char[]>(need), need});
            aligned = 0;
        }
        m_offset = aligned + bytes;
        return m_chunks.back().data.get() + aligned;
    }

    void reset() noexcept { m_offset = 0; m_chunks.clear(); }
    std::size_t bytes_used() const noexcept
    { return m_chunks.empty() ? 0 : m_offset; }
    std::size_t chunk_count() const noexcept { return m_chunks.size(); }

private:
    struct Chunk { std::unique_ptr<unsigned char[]> data; std::size_t size; };
    std::size_t m_chunk_size;
    std::size_t m_offset = 0;
    std::vector<Chunk> m_chunks;
};

template <class T>
class arena_allocator {
public:
    using value_type = T;
    explicit arena_allocator(Arena& arena) noexcept : m_arena(&arena) {}
    template <class U>
    arena_allocator(const arena_allocator<U>& other) noexcept : m_arena(other.arena()) {}
    Arena* arena() const noexcept { return m_arena; }

    T* allocate(std::size_t n)
    { return static_cast<T*>(m_arena->allocate(n * sizeof(T), alignof(T))); }
    void deallocate(T*, std::size_t) noexcept {} // reclaimed on Arena::reset

    template <class U>
    bool operator==(const arena_allocator<U>& o) const noexcept
    { return m_arena == o.arena(); }
private:
    Arena* m_arena;
};

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_ARENA_ALLOCATOR_H_
