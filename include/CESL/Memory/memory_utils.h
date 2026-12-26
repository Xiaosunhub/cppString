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

// <CESL/Memory/memory_utils.h> — alignment and byte-span helpers
#ifndef CESL_MEMORY_MEMORY_UTILS_H_
#define CESL_MEMORY_MEMORY_UTILS_H_

#include <CESL/Config.h>
#include <cstddef>
#include <cstdint>

namespace CESL {
namespace memory {

template <class T>
constexpr std::size_t aligned_size(std::size_t bytes, std::size_t alignment = alignof(T)) noexcept
{
    if (alignment == 0) return bytes;
    return (bytes + alignment - 1) / alignment * alignment;
}

inline constexpr bool is_power_of_two(std::size_t n) noexcept
{ return n != 0 && (n & (n - 1)) == 0; }

inline constexpr bool is_aligned(const void* ptr, std::size_t alignment) noexcept
{ return alignment != 0 && (reinterpret_cast<std::uintptr_t>(ptr) % alignment) == 0; }

template <class T>
constexpr bool is_aligned(const void* ptr) noexcept
{ return is_aligned(ptr, alignof(T)); }

inline std::size_t bytes_between(const void* begin, const void* end) noexcept
{
    auto a = reinterpret_cast<std::uintptr_t>(begin);
    auto b = reinterpret_cast<std::uintptr_t>(end);
    return b >= a ? static_cast<std::size_t>(b - a) : static_cast<std::size_t>(a - b);
}

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_MEMORY_UTILS_H_
