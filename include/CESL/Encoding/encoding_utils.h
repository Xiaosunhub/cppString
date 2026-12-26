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

// <CESL/Encoding/encoding_utils.h> — BOM detection/stripping and UTF-8 validation helpers
#ifndef CESL_ENCODING_ENCODING_UTILS_H_
#define CESL_ENCODING_ENCODING_UTILS_H_

#include <CESL/String/utf8.h>
#include <CESL/String/encoding.h>

namespace CESL {
namespace encoding {

enum class ByteOrderMark { None, Utf8, Utf16Le, Utf16Be, Utf32Le, Utf32Be };

inline ByteOrderMark detect_bom(const String& bytes) noexcept
{
    if (bytes.size() >= 4 &&
        static_cast<unsigned char>(bytes[0]) == 0xFF &&
        static_cast<unsigned char>(bytes[1]) == 0xFE &&
        bytes[2] == 0 && bytes[3] == 0) return ByteOrderMark::Utf32Le;
    if (bytes.size() >= 4 && bytes[0] == 0 && bytes[1] == 0 &&
        static_cast<unsigned char>(bytes[2]) == 0xFE &&
        static_cast<unsigned char>(bytes[3]) == 0xFF) return ByteOrderMark::Utf32Be;
    if (bytes.size() >= 3 &&
        static_cast<unsigned char>(bytes[0]) == 0xEF &&
        static_cast<unsigned char>(bytes[1]) == 0xBB &&
        static_cast<unsigned char>(bytes[2]) == 0xBF) return ByteOrderMark::Utf8;
    if (bytes.size() >= 2 &&
        static_cast<unsigned char>(bytes[0]) == 0xFF &&
        static_cast<unsigned char>(bytes[1]) == 0xFE) return ByteOrderMark::Utf16Le;
    if (bytes.size() >= 2 &&
        static_cast<unsigned char>(bytes[0]) == 0xFE &&
        static_cast<unsigned char>(bytes[1]) == 0xFF) return ByteOrderMark::Utf16Be;
    return ByteOrderMark::None;
}

inline std::size_t bom_length(ByteOrderMark bom) noexcept
{
    switch (bom)
    {
        case ByteOrderMark::Utf8: return 3;
        case ByteOrderMark::Utf16Le: case ByteOrderMark::Utf16Be: return 2;
        case ByteOrderMark::Utf32Le: case ByteOrderMark::Utf32Be: return 4;
        default: return 0;
    }
}

inline String strip_bom(const String& bytes)
{
    const std::size_t n = bom_length(detect_bom(bytes));
    return bytes.substr(n);
}

} // namespace encoding
} // namespace CESL

#endif // CESL_ENCODING_ENCODING_UTILS_H_
