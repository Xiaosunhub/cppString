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

// <CESL/Crypto/crypto_utils.h> — constant-time comparison, digest helpers and byte XOR
#ifndef CESL_CRYPTO_CRYPTO_UTILS_H_
#define CESL_CRYPTO_CRYPTO_UTILS_H_

#include <CESL/Crypto/hash_sha256.h>
#include <cstdint>
#include <CESL/String/cppString.h>

namespace CESL {
namespace crypto {

// Constant-time byte comparison to mitigate timing side channels.
inline bool constant_time_equal(const void* a, const void* b, std::size_t n) noexcept
{
    const auto* pa = static_cast<const unsigned char*>(a);
    const auto* pb = static_cast<const unsigned char*>(b);
    unsigned diff = 0;
    for (std::size_t i = 0; i < n; ++i)
        diff |= static_cast<unsigned>(pa[i] ^ pb[i]);
    return diff == 0;
}

inline String digest_hex(const void* data, std::size_t len)
{
    return sha256(String(static_cast<const char*>(data), len));
}

inline String xor_bytes(const String& lhs, const String& rhs)
{
    if (lhs.size() != rhs.size())
        throw CESL::Invalid_Argument("crypto: XOR operand size mismatch");
    String out(lhs.size(), '\0');
    for (std::size_t i = 0; i < lhs.size(); ++i)
        out[i] = static_cast<char>(lhs[i] ^ rhs[i]);
    return out;
}

} // namespace crypto
} // namespace CESL

#endif // CESL_CRYPTO_CRYPTO_UTILS_H_
