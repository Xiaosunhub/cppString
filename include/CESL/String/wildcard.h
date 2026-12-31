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

// <CESL/String/wildcard.h> — glob-style wildcard matching ('*' and '?')
#ifndef CESL_STRING_WILDCARD_H_
#define CESL_STRING_WILDCARD_H_

#include <CESL/Config.h>
#include <string_view>
#include <string>
#include <vector>
#include <cctype>

namespace CESL {
namespace wildcard {

// Returns true when text matches pattern. '*' matches any sequence (including
// empty), '?' matches exactly one character. case_insensitive compares
// characters after folding both to lower case.
inline bool matches(std::string_view text, std::string_view pattern,
                    bool case_insensitive = false) noexcept
{
    auto eq = [case_insensitive](char a, char b) noexcept {
        if (a == b) return true;
        if (!case_insensitive) return false;
        return std::tolower(static_cast<unsigned char>(a)) ==
               std::tolower(static_cast<unsigned char>(b));
    };

    std::size_t t = 0, p = 0;
    std::size_t star = std::string_view::npos, mark = 0;
    while (t < text.size())
    {
        if (p < pattern.size() && (pattern[p] == '?' || eq(pattern[p], text[t])))
        {
            ++p;
            ++t;
        }
        else if (p < pattern.size() && pattern[p] == '*')
        {
            star = p++;
            mark = t;
        }
        else if (star != std::string_view::npos)
        {
            p = star + 1;
            t = ++mark;
        }
        else
        {
            return false;
        }
    }
    while (p < pattern.size() && pattern[p] == '*') ++p;
    return p == pattern.size();
}

// Convenience overload: CESL::String converts implicitly to std::string_view,
// so both overloads below accept literals, std::string and CESL::String alike.

// Returns true when the text matches at least one pattern in the list.
inline bool matches_any(std::string_view text,
                        const std::vector<String>& patterns,
                        bool case_insensitive = false)
{
    for (const auto& pattern : patterns)
        if (matches(text, std::string_view(pattern), case_insensitive))
            return true;
    return false;
}

// True when the pattern contains at least one wildcard metacharacter.
inline bool is_pattern(std::string_view pattern) noexcept
{
    return pattern.find('*') != std::string_view::npos ||
           pattern.find('?') != std::string_view::npos;
}

// Expands a directory-style prefix: "C:/foo/*.h" -> "C:/foo/" for callers
// that want to combine the directory part with their own iteration.
inline String base_path(std::string_view pattern) noexcept
{
    const auto pos = pattern.find_last_of("*?");
    if (pos == std::string_view::npos) return String(pattern.data(), pattern.size());
    const auto sep = pattern.find_last_of("/\\", pos);
    if (sep == std::string_view::npos) return String();
    return String(pattern.data(), sep + 1);
}

} // namespace wildcard
} // namespace CESL

#endif // CESL_STRING_WILDCARD_H_
