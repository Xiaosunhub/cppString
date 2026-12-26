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

// <CESL/String/string_view_utils.h> — constexpr helpers for std::string_view and CESL::String_view
#ifndef CESL_STRING_STRING_VIEW_UTILS_H_
#define CESL_STRING_STRING_VIEW_UTILS_H_

#include <CESL/Config.h>
#include <CESL/String/cppString_view.h>
#include <string_view>
#include <vector>
#include <algorithm>

namespace CESL {
namespace string_view_utils {

// ---- prefix / suffix -------------------------------------------------
template <class View>
constexpr bool starts_with(View text, View prefix) noexcept
{ return text.size() >= prefix.size() &&
         text.compare(0, prefix.size(), prefix) == 0; }

template <class View>
constexpr bool ends_with(View text, View suffix) noexcept
{ return text.size() >= suffix.size() &&
         text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0; }

// Remove prefix/suffix in place; returns false when absent.
template <class View>
constexpr bool strip_prefix(View& text, View prefix) noexcept
{
    if (!starts_with(text, prefix)) return false;
    text.remove_prefix(prefix.size());
    return true;
}

template <class View>
constexpr bool strip_suffix(View& text, View suffix) noexcept
{
    if (!ends_with(text, suffix)) return false;
    text.remove_suffix(suffix.size());
    return true;
}

// ---- constexpr trimming ----------------------------------------------
constexpr std::string_view trim(std::string_view text,
    std::string_view chars = " \t\r\n\v\f") noexcept
{
    const std::size_t b = text.find_first_not_of(chars);
    if (b == std::string_view::npos) return {};
    const std::size_t e = text.find_last_not_of(chars);
    return text.substr(b, e - b + 1);
}

// ---- structural queries ----------------------------------------------
inline std::string_view common_prefix(std::string_view a, std::string_view b) noexcept
{
    std::size_t n = 0;
    while (n < a.size() && n < b.size() && a[n] == b[n]) ++n;
    return a.substr(0, n);
}

inline std::size_t count(std::string_view text, std::string_view needle) noexcept
{
    if (needle.empty()) return text.size() + 1;
    std::size_t total = 0, at = 0;
    while ((at = text.find(needle, at)) != std::string_view::npos)
    { ++total; at += needle.size(); }
    return total;
}

inline std::vector<std::string_view> split_view(std::string_view text,
    std::string_view delimiter, bool keep_empty = false)
{
    std::vector<std::string_view> out;
    if (delimiter.empty())
    {
        for (char c : text) out.emplace_back(&c, 1);
        return out;
    }
    std::size_t at = 0, pos = 0;
    while ((pos = text.find(delimiter, at)) != std::string_view::npos)
    {
        auto part = text.substr(at, pos - at);
        if (keep_empty || !part.empty()) out.push_back(part);
        at = pos + delimiter.size();
    }
    auto tail = text.substr(at);
    if (keep_empty || !tail.empty()) out.push_back(tail);
    return out;
}

constexpr bool is_ascii(std::string_view text) noexcept
{
    for (unsigned char c : text) if (c > 0x7Fu) return false;
    return true;
}

inline bool equals_ignore_case(std::string_view a, std::string_view b) noexcept
{
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        unsigned char x = static_cast<unsigned char>(a[i]);
        unsigned char y = static_cast<unsigned char>(b[i]);
        if (x >= 'A' && x <= 'Z') x = static_cast<unsigned char>(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = static_cast<unsigned char>(y - 'A' + 'a');
        if (x != y) return false;
    }
    return true;
}

} // namespace string_view_utils
} // namespace CESL

#endif // CESL_STRING_STRING_VIEW_UTILS_H_
