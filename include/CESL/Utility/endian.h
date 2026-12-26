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

// <CESL/Utility/endian.h> — portable byte-order swap and serialization helpers
#ifndef CESL_UTILITY_ENDIAN_H_
#define CESL_UTILITY_ENDIAN_H_

#include <CESL/Config.h>
#include <cstdint>
#include <type_traits>

namespace CESL {
namespace utility {

inline constexpr std::uint16_t bswap16(std::uint16_t v) noexcept
{ return static_cast<std::uint16_t>((v >> 8) | (v << 8)); }

inline constexpr std::uint32_t bswap32(std::uint32_t v) noexcept
{
    return ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) |
           ((v & 0x00FF0000u) >> 8)  | ((v & 0xFF000000u) >> 24);
}

inline constexpr std::uint64_t bswap64(std::uint64_t v) noexcept
{
    return ((v & 0x00000000000000FFULL) << 56) | ((v & 0x000000000000FF00ULL) << 40) |
           ((v & 0x0000000000FF0000ULL) << 24) | ((v & 0x00000000FF000000ULL) << 8)  |
           ((v & 0x000000FF00000000ULL) >> 8)  | ((v & 0x0000FF0000000000ULL) >> 24) |
           ((v & 0x00FF000000000000ULL) >> 40) | ((v & 0xFF00000000000000ULL) >> 56);
}

template <class T>
constexpr T to_big_endian(T v) noexcept
{
    static_assert(std::is_unsigned_v<T>);
#ifdef CESL_BIG_ENDIAN
    return v;
#else
    if constexpr (sizeof(T) == 2) return bswap16(v);
    else if constexpr (sizeof(T) == 4) return bswap32(v);
    else if constexpr (sizeof(T) == 8) return bswap64(v);
    else return v;
#endif
}

template <class T>
constexpr T from_big_endian(T v) noexcept { return to_big_endian(v); }

inline bool system_is_little_endian() noexcept
{
#ifdef CESL_BIG_ENDIAN
    return false;
#else
    return true;
#endif
}

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_ENDIAN_H_
