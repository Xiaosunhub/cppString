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

// <CESL/String/string_utils.h> — trim / split / join / replace helpers built on CESL::String
#ifndef CESL_STRING_STRING_UTILS_H_
#define CESL_STRING_STRING_UTILS_H_

#include <CESL/String/cppString.h>
#include <CESL/String/string_view_utils.h>
#include <vector>

namespace CESL {
namespace string_utils {

using CESL::String;

// Trim characters from both ends (defaults to ASCII whitespace).
inline String trim(const String& text, const String& chars = " \t\r\n\v\f")
{
    const std::size_t b = text.find_first_not_of(chars);
    if (b == String::npos) return String();
    return text.substr(b, text.find_last_not_of(chars) - b + 1);
}

inline String trim_left(const String& text, const String& chars = " \t\r\n\v\f")
{
    const std::size_t b = text.find_first_not_of(chars);
    return b == String::npos ? String() : text.substr(b);
}

inline String trim_right(const String& text, const String& chars = " \t\r\n\v\f")
{
    const std::size_t e = text.find_last_not_of(chars);
    return e == String::npos ? String() : text.substr(0, e + 1);
}

// Split by delimiter; empty delimiter yields one single-character piece per byte.
inline std::vector<String> split(const String& text, const String& delimiter,
    bool keep_empty = false)
{
    std::vector<String> out;
    if (delimiter.empty())
    {
        out.reserve(text.size());
        for (std::size_t i = 0; i < text.size(); ++i) out.emplace_back(1, text[i]);
        return out;
    }
    std::size_t at = 0, pos = 0;
    while ((pos = text.find(delimiter, at)) != String::npos)
    {
        String part = text.substr(at, pos - at);
        if (keep_empty || !part.empty()) out.push_back(std::move(part));
        at = pos + delimiter.size();
    }
    String tail = text.substr(at);
    if (keep_empty || !tail.empty()) out.push_back(std::move(tail));
    return out;
}

inline String join(const std::vector<String>& parts, const String& separator)
{
    String out;
    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        if (i) out += separator;
        out += parts[i];
    }
    return out;
}

// Replace all occurrences with a single forward pass (from == to is a no-op).
inline String replace_all(const String& text, const String& from, const String& to)
{
    if (from.empty() || from == to) return text;
    String out;
    out.reserve(text.size());
    std::size_t at = 0, pos = 0;
    while ((pos = text.find(from, at)) != String::npos)
    {
        out += text.substr(at, pos - at);
        out += to;
        at = pos + from.size();
    }
    out += text.substr(at);
    return out;
}

inline String replace_first(const String& text, const String& from, const String& to)
{
    if (from.empty()) return text;
    const std::size_t pos = text.find(from);
    if (pos == String::npos) return text;
    String out = text.substr(0, pos);
    out += to;
    out += text.substr(pos + from.size());
    return out;
}

// Repeats text count times; throws Invalid_Argument on excessive size.
inline String repeat(const String& text, std::size_t count)
{
    if (count == 0 || text.empty()) return String();
    if (count > String::npos / text.size())
        throw CESL::Invalid_Argument("string_utils: repeat size overflow");
    String out;
    out.reserve(text.size() * count);
    for (std::size_t i = 0; i < count; ++i) out += text;
    return out;
}

} // namespace string_utils
} // namespace CESL

#endif // CESL_STRING_STRING_UTILS_H_
