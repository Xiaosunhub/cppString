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

// <CESL/Utility/uuid.h> — RFC 4122 version-4 UUID generation and formatting
#ifndef CESL_UTILITY_UUID_H_
#define CESL_UTILITY_UUID_H_

#include <CESL/String/cppString.h>
#include <random>
#include <array>
#include <cstdint>
#include <cstdio>

namespace CESL {
namespace utility {

struct Uuid {
    std::array<std::uint8_t, 16> bytes{};

    static Uuid random()
    {
        Uuid u;
        std::random_device rd;
        std::mt19937_64 gen((static_cast<std::uint64_t>(rd()) << 32) ^ rd());
        for (int i = 0; i < 16; i += 8)
        {
            const std::uint64_t v = gen();
            for (int j = 0; j < 8 && i + j < 16; ++j)
                u.bytes[i + j] = static_cast<std::uint8_t>((v >> (8 * j)) & 0xFFu);
        }
        u.bytes[6] = static_cast<std::uint8_t>((u.bytes[6] & 0x0Fu) | 0x40u);
        u.bytes[8] = static_cast<std::uint8_t>((u.bytes[8] & 0x3Fu) | 0x80u);
        return u;
    }
    CESL::String to_string() const
    {
        char buf[37];
        std::snprintf(buf, sizeof(buf),
            "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
            bytes[0],bytes[1],bytes[2],bytes[3],bytes[4],bytes[5],bytes[6],bytes[7],
            bytes[8],bytes[9],bytes[10],bytes[11],bytes[12],bytes[13],bytes[14],bytes[15]);
        return CESL::String(buf);
    }
    bool operator==(const Uuid&) const noexcept = default;
};

inline CESL::String make_uuid() { return Uuid::random().to_string(); }

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_UUID_H_
