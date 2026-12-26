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

// <CESL/String/encoding.h> — encoding conversion facade reusing CESL::coding and CESL::utf8
#ifndef CESL_STRING_ENCODING_H_
#define CESL_STRING_ENCODING_H_

#include <CESL/String/coding.h>
#include <CESL/String/utf8.h>
#include <CESL/String/cppString.h>

namespace CESL {
namespace encoding {

using CESL::coding::toBase64;
using CESL::coding::fromBase64;
using CESL::coding::toBase64Url;
using CESL::coding::fromBase64Url;
using CESL::coding::toHex;
using CESL::coding::fromHex;
using CESL::coding::toBase32;
using CESL::coding::fromBase32;
using CESL::coding::toBase58;
using CESL::coding::fromBase58;
using CESL::coding::urlEncode;
using CESL::coding::urlDecode;

// Validate UTF-8 and strip a leading BOM if present.
inline bool is_utf8(const String& text) noexcept { return CESL::utf8::is_valid(text); }

inline String normalize_utf8(const String& text)
{
    if (!CESL::utf8::is_valid(text))
        throw CESL::Invalid_Conversion("encoding: invalid UTF-8 sequence");
    return CESL::utf8::strip_bom(text);
}

// Encode a single Unicode code point as UTF-8; validates scalar range.
inline String encode_codepoint(char32_t cp)
{
    if (cp > 0x10FFFFu || (cp >= 0xD800u && cp <= 0xDFFFu))
        throw CESL::Invalid_Argument("encoding: invalid Unicode scalar value");
    return CESL::utf8::from_codepoint(cp);
}

// ---- transcoding helpers ---------------------------------------------
// UTF-16LE / UTF-16BE / UTF-32LE / UTF-32BE <-> UTF-8 (no locale dependency).
inline String from_utf16(const String& bytes, bool little_endian = true)
{
    if (bytes.size() % 2 != 0)
        throw CESL::Invalid_Conversion("encoding: odd UTF-16 byte count");
    String out;
    for (std::size_t i = 0; i < bytes.size(); i += 2)
    {
        const unsigned hi = static_cast<unsigned char>(bytes[i + (little_endian ? 1 : 0)]);
        const unsigned lo = static_cast<unsigned char>(bytes[i + (little_endian ? 0 : 1)]);
        char32_t cp = static_cast<char32_t>((hi << 8) | lo);
        if (cp >= 0xD800u && cp <= 0xDBFFu && i + 4 <= bytes.size())
        {
            const unsigned hi2 = static_cast<unsigned char>(bytes[i + 2 + (little_endian ? 1 : 0)]);
            const unsigned lo2 = static_cast<unsigned char>(bytes[i + 2 + (little_endian ? 0 : 1)]);
            const char32_t low = static_cast<char32_t>((hi2 << 8) | lo2);
            if (low >= 0xDC00u && low <= 0xDFFFu)
            {
                cp = 0x10000u + ((cp - 0xD800u) << 10) + (low - 0xDC00u);
                i += 2;
            }
        }
        out += CESL::utf8::from_codepoint(cp);
    }
    return out;
}

inline String to_utf16(const String& utf8, bool little_endian = true)
{
    String out;
    for (char32_t cp : CESL::utf8::codepoints(utf8))
    {
        unsigned units[2] = {0, 0};
        int count = 1;
        if (cp > 0xFFFFu)
        {
            const char32_t v = cp - 0x10000u;
            units[0] = 0xD800u + (v >> 10);
            units[1] = 0xDC00u + (v & 0x3FFu);
            count = 2;
        }
        else units[0] = cp;
        for (int k = 0; k < count; ++k)
        {
            out.push_back(static_cast<char>(little_endian ? (units[k] & 0xFFu) : (units[k] >> 8)));
            out.push_back(static_cast<char>(little_endian ? (units[k] >> 8) : (units[k] & 0xFFu)));
        }
    }
    return out;
}

} // namespace encoding
} // namespace CESL

#endif // CESL_STRING_ENCODING_H_
