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

// <CESL/Algorithm/hash_utils.h> — hash facade reusing CESL/Algorithm/checksum.h
#ifndef CESL_ALGORITHM_HASH_UTILS_H_
#define CESL_ALGORITHM_HASH_UTILS_H_

#include <CESL/Algorithm/checksum.h>
#include <functional>
#include <string>
#include <cstdint>
#include <CESL/String/cppString.h>

namespace CESL {
namespace algorithm {

using CESL::checksum::crc32;

inline std::uint32_t crc32_bytes(const void* data, std::size_t length) noexcept
{ return crc32(CESL::String(static_cast<const char*>(data), length)); }

// FNV-1a 64-bit hash over raw bytes (std::byte / char / unsigned char).
inline std::uint64_t fnv1a64(const void* data, std::size_t length) noexcept
{
    const auto* bytes = static_cast<const unsigned char*>(data);
    std::uint64_t h = 14695981039346656037ULL;
    for (std::size_t i = 0; i < length; ++i)
    { h ^= bytes[i]; h *= 1099511628211ULL; }
    return h;
}

inline std::uint64_t hash_bytes(const void* data, std::size_t length) noexcept
{ return fnv1a64(data, length); }

// Combine two hashes in an order-sensitive way.
inline std::uint64_t hash_combine(std::uint64_t seed, std::uint64_t value) noexcept
{ return seed ^ (value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2)); }

} // namespace algorithm
} // namespace CESL

#endif // CESL_ALGORITHM_HASH_UTILS_H_
