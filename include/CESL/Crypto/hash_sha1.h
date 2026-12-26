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

// <CESL/Crypto/hash_sha1.h> — FIPS 180-4 SHA-1 digest (header-only, zero dependencies)
#ifndef CESL_CRYPTO_HASH_SHA1_H_
#define CESL_CRYPTO_HASH_SHA1_H_

#include <CESL/String/cppString.h>
#include <array>
#include <cstdint>
#include <cstring>
#include <sstream>
#include <iomanip>

namespace CESL {
namespace crypto {

inline std::array<std::uint8_t, 20> sha1_bytes(const void* data, std::size_t len) noexcept
{
    const auto* input = static_cast<const std::uint8_t*>(data);
    const std::uint64_t bit_len = static_cast<std::uint64_t>(len) * 8ULL;
    const std::size_t padded = ((len + 9 + 63) / 64) * 64;
    std::vector<std::uint8_t> msg(padded, 0);
    if (len) std::memcpy(msg.data(), input, len);
    msg[len] = 0x80u;
    for (std::size_t i = 0; i < 8; ++i)
        msg[padded - 1 - i] = static_cast<std::uint8_t>((bit_len >> (8*i)) & 0xFFu);
    std::uint32_t h[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu,
                          0x10325476u, 0xC3D2E1F0u};
    for (std::size_t off = 0; off < padded; off += 64)
    {
        std::uint32_t w[80];
        for (std::size_t i = 0; i < 16; ++i)
            w[i] = (static_cast<std::uint32_t>(msg[off+4*i]) << 24) |
                   (static_cast<std::uint32_t>(msg[off+4*i+1]) << 16) |
                   (static_cast<std::uint32_t>(msg[off+4*i+2]) << 8) |
                    static_cast<std::uint32_t>(msg[off+4*i+3]);
        for (std::size_t i = 16; i < 80; ++i)
        { const std::uint32_t v = w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16];
          w[i] = (v << 1) | (v >> 31); }
        std::uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (unsigned i = 0; i < 80; ++i)
        {
            std::uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999u; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1u; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDCu; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6u; }
            const std::uint32_t tmp = ((a << 5) | (a >> 27)) + f + e + k + w[i];
            e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = tmp;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    std::array<std::uint8_t, 20> out{};
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 4; ++j)
            out[i*4+j] = static_cast<std::uint8_t>((h[i] >> (24 - 8*j)) & 0xFFu);
    return out;
}

inline String sha1(const String& data)
{
    auto digest = sha1_bytes(data.data(), data.size());
    std::ostringstream oss;
    for (std::uint8_t b : digest) oss << std::hex << std::setfill('0') << std::setw(2)
                                      << static_cast<unsigned>(b);
    return String(oss.str());
}

} // namespace crypto
} // namespace CESL

#endif // CESL_CRYPTO_HASH_SHA1_H_
