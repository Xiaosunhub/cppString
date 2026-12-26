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

// <CESL/Crypto/hash_md5.h> — RFC 1321 MD5 digest (header-only, zero dependencies)
#ifndef CESL_CRYPTO_HASH_MD5_H_
#define CESL_CRYPTO_HASH_MD5_H_

#include <CESL/String/cppString.h>
#include <array>
#include <cstdint>
#include <cstring>
#include <sstream>
#include <iomanip>

namespace CESL {
namespace crypto {

inline std::array<std::uint8_t, 16> md5_bytes(const void* data, std::size_t len) noexcept
{
    const auto* input = static_cast<const std::uint8_t*>(data);
    static constexpr std::uint32_t K[64] = {
        0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,
        0xa8304613u,0xfd469501u,0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,
        0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,0xf61e2562u,0xc040b340u,
        0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
        0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,
        0x676f02d9u,0x8d2a4c8au,0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,
        0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,0x289b7ec6u,0xeaa127fau,
        0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
        0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,
        0xffeff47du,0x85845dd1u,0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,
        0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u};
    static constexpr unsigned S[64] = {
        7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
        5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,
        4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
        6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21};
    std::uint32_t a0 = 0x67452301u, b0 = 0xefcdab89u,
                  c0 = 0x98badcfeu, d0 = 0x10325476u;
    const std::uint64_t bit_len = static_cast<std::uint64_t>(len) * 8ULL;
    const std::size_t padded = ((len + 9 + 63) / 64) * 64;
    std::vector<std::uint8_t> msg(padded, 0);
    if (len) std::memcpy(msg.data(), input, len);
    msg[len] = 0x80u;
    for (std::size_t i = 0; i < 8; ++i)
        msg[padded - 8 + i] = static_cast<std::uint8_t>((bit_len >> (8 * i)) & 0xFFu);
    for (std::size_t off = 0; off < padded; off += 64)
    {
        std::uint32_t m[16];
        for (std::size_t i = 0; i < 16; ++i)
            m[i] = static_cast<std::uint32_t>(msg[off + 4*i]) |
                   (static_cast<std::uint32_t>(msg[off + 4*i+1]) << 8) |
                   (static_cast<std::uint32_t>(msg[off + 4*i+2]) << 16) |
                   (static_cast<std::uint32_t>(msg[off + 4*i+3]) << 24);
        std::uint32_t a = a0, b = b0, c = c0, d = d0;
        for (unsigned i = 0; i < 64; ++i)
        {
            std::uint32_t f; unsigned g;
            if (i < 16) { f = (b & c) | (~b & d); g = i; }
            else if (i < 32) { f = (d & b) | (~d & c); g = (5*i + 1) % 16; }
            else if (i < 48) { f = b ^ c ^ d; g = (3*i + 5) % 16; }
            else { f = c ^ (b | ~d); g = (7*i) % 16; }
            f += a + K[i] + m[g];
            a = d; d = c; c = b;
            b += ((f << S[i]) | (f >> (32 - S[i])));
        }
        a0 += a; b0 += b; c0 += c; d0 += d;
    }
    std::array<std::uint8_t, 16> out{};
    const std::uint32_t words[4] = {a0, b0, c0, d0};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            out[i*4+j] = static_cast<std::uint8_t>((words[i] >> (8*j)) & 0xFFu);
    return out;
}

inline String md5(const String& data)
{
    auto digest = md5_bytes(data.data(), data.size());
    std::ostringstream oss;
    for (std::uint8_t b : digest) oss << std::hex << std::setfill('0') << std::setw(2)
                                      << static_cast<unsigned>(b);
    return String(oss.str());
}

} // namespace crypto
} // namespace CESL

#endif // CESL_CRYPTO_HASH_MD5_H_
