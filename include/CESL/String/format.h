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

// <CESL/String/format.h> — lightweight {} placeholder formatter with brace escaping
#ifndef CESL_STRING_FORMAT_H_
#define CESL_STRING_FORMAT_H_

#include <CESL/String/cppString.h>
#include <sstream>
#include <vector>

namespace CESL {
namespace string_format {

// Formats a pattern containing "{}" placeholders. "{{" and "}}" escape
// literal braces. Too few arguments throw Invalid_Argument; extra arguments
// are ignored.
inline String format_with(const String& pattern, const std::vector<String>& args)
{
    String out;
    out.reserve(pattern.size() + args.size() * 8);
    std::size_t arg = 0;
    for (std::size_t i = 0; i < pattern.size(); ++i)
    {
        const char c = pattern[i];
        if (c == '{')
        {
            if (i + 1 < pattern.size() && pattern[i + 1] == '{')
            { out.push_back('{'); ++i; continue; }
            std::size_t close = pattern.find('}', i + 1);
            if (close == String::npos)
                throw CESL::Invalid_Argument("format: unmatched '{'");
            if (close != i + 1)
            {
                String index = pattern.substr(i + 1, close - i - 1);
                for (char d : index)
                    if (d < '0' || d > '9')
                        throw CESL::Invalid_Argument("format: invalid placeholder");
            }
            if (arg >= args.size())
                throw CESL::Invalid_Argument("format: too few arguments");
            out += args[arg++];
            i = close;
        }
        else if (c == '}')
        {
            if (i + 1 < pattern.size() && pattern[i + 1] == '}')
            { out.push_back('}'); ++i; continue; }
            throw CESL::Invalid_Argument("format: unmatched '}'");
        }
        else out.push_back(c);
    }
    return out;
}

namespace detail {
inline void collect(std::vector<String>&) {}

template <class T, class... Rest>
void collect(std::vector<String>& out, T&& first, Rest&&... rest)
{
    std::ostringstream oss;
    oss << std::forward<T>(first);
    out.emplace_back(oss.str());
    collect(out, std::forward<Rest>(rest)...);
}
} // namespace detail

template <class... Args>
String format(const String& pattern, Args&&... args)
{
    std::vector<String> values;
    values.reserve(sizeof...(Args));
    detail::collect(values, std::forward<Args>(args)...);
    return format_with(pattern, values);
}

inline String format(const String& pattern, const std::vector<String>& args)
{ return format_with(pattern, args); }

// Escapes braces so a string can be used as a format pattern.
inline String escape(const String& text)
{
    String out;
    out.reserve(text.size() * 2);
    for (char c : text)
    {
        if (c == '{' || c == '}') out.push_back(c);
        out.push_back(c);
    }
    return out;
}

} // namespace string_format
} // namespace CESL

#endif // CESL_STRING_FORMAT_H_
