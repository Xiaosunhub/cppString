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

// <CESL/String/case_convert.h> — ASCII case conversion and identifier-case helpers
#ifndef CESL_STRING_CASE_CONVERT_H_
#define CESL_STRING_CASE_CONVERT_H_

#include <CESL/String/cppString.h>
#include <cctype>

namespace CESL {
namespace case_convert {

inline String to_lower(const String& text)
{
    String out = text;
    for (std::size_t i = 0; i < out.size(); ++i)
        out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
    return out;
}

inline String to_upper(const String& text)
{
    String out = text;
    for (std::size_t i = 0; i < out.size(); ++i)
        out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[i])));
    return out;
}

inline String capitalize(const String& text)
{
    if (text.empty()) return text;
    String out = to_lower(text);
    out[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[0])));
    return out;
}

inline String title_case(const String& text)
{
    String out = to_lower(text);
    bool boundary = true;
    for (std::size_t i = 0; i < out.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(out[i]);
        if (std::isalnum(c))
        {
            if (boundary) out[i] = static_cast<char>(std::toupper(c));
            boundary = false;
        }
        else boundary = true;
    }
    return out;
}

// Converts identifier separators (space, '-', '_') into camelCase.
inline String to_camel_case(const String& text)
{
    String out;
    bool upper_next = false;
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const unsigned char c = static_cast<unsigned char>(text[i]);
        if (c == ' ' || c == '-' || c == '_')
        { upper_next = !out.empty(); continue; }
        out.push_back(static_cast<char>(upper_next ? std::toupper(c) : std::tolower(c)));
        upper_next = false;
    }
    return out;
}

// Converts camelCase / PascalCase into snake_case.
inline String to_snake_case(const String& text)
{
    String out;
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(text[i]);
        if (c == '-' || c == ' ') c = '_';
        if (c >= 'A' && c <= 'Z')
        {
            if (!out.empty() && out.back() != '_') out.push_back('_');
            c = static_cast<unsigned char>(c - 'A' + 'a');
        }
        out.push_back(static_cast<char>(c));
    }
    return out;
}

inline String to_kebab_case(const String& text)
{
    String out = to_snake_case(text);
    for (char& c : out) if (c == '_') c = '-';
    return out;
}

} // namespace case_convert
} // namespace CESL

#endif // CESL_STRING_CASE_CONVERT_H_
