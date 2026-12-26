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

// <CESL/String/numeric_convert.h> — checked string <-> numeric conversions with overflow validation
#ifndef CESL_STRING_NUMERIC_CONVERT_H_
#define CESL_STRING_NUMERIC_CONVERT_H_

#include <CESL/String/cppString.h>
#include <charconv>
#include <limits>
#include <sstream>
#include <type_traits>

namespace CESL {
namespace numeric_convert {

// Parses an integer with full range checking; throws Invalid_Argument on
// empty input, bad characters or overflow. base must be 2..36 (10 by default).
template <class T>
requires std::is_integral_v<T>
T parse_int(const String& text, int base = 10)
{
    if (base < 2 || base > 36)
        throw CESL::Invalid_Argument("numeric_convert: base out of range");
    String trimmed = text;
    const std::size_t b = trimmed.find_first_not_of(" \t\r\n");
    if (b == String::npos)
        throw CESL::Invalid_Argument("numeric_convert: empty integer");
    const std::size_t e = trimmed.find_last_not_of(" \t\r\n");
    trimmed = trimmed.substr(b, e - b + 1);
    if (trimmed.empty()) throw CESL::Invalid_Argument("numeric_convert: empty integer");
    std::size_t pos = 0;
    if (trimmed[0] == '+' || trimmed[0] == '-') pos = 1;
    if (pos == trimmed.size())
        throw CESL::Invalid_Argument("numeric_convert: sign without digits");
    if (base == 10 && (trimmed[0] == '0') && trimmed.size() > 1 &&
        (trimmed[1] == 'x' || trimmed[1] == 'X'))
    { base = 16; pos = 2; }
    if (pos >= trimmed.size())
        throw CESL::Invalid_Argument("numeric_convert: missing digits");

    unsigned long long acc = 0;
    const bool neg = trimmed[0] == '-';
    const unsigned long long limit = neg
        ? static_cast<unsigned long long>(std::numeric_limits<T>::max()) + 1ULL
        : static_cast<unsigned long long>(std::numeric_limits<T>::max());
    for (; pos < trimmed.size(); ++pos)
    {
        unsigned char c = static_cast<unsigned char>(trimmed[pos]);
        unsigned digit = 0;
        if (c >= '0' && c <= '9') digit = static_cast<unsigned>(c - '0');
        else if (c >= 'a' && c <= 'z') digit = static_cast<unsigned>(c - 'a' + 10);
        else if (c >= 'A' && c <= 'Z') digit = static_cast<unsigned>(c - 'A' + 10);
        else throw CESL::Invalid_Argument("numeric_convert: invalid digit");
        if (digit >= static_cast<unsigned>(base))
            throw CESL::Invalid_Argument("numeric_convert: digit out of base");
        if (acc > (limit - digit) / static_cast<unsigned long long>(base))
            throw CESL::Invalid_Argument("numeric_convert: integer overflow");
        acc = acc * static_cast<unsigned long long>(base) + digit;
    }
    if (neg)
    {
        if constexpr (std::is_unsigned_v<T>)
            throw CESL::Invalid_Argument("numeric_convert: negative unsigned value");
        else if (acc == limit)
            return std::numeric_limits<T>::min();
        else
            return static_cast<T>(-static_cast<long long>(acc));
    }
    return static_cast<T>(acc);
}

template <class T>
requires std::is_floating_point_v<T>
T parse_float(const String& text)
{
    std::size_t pos = 0;
    const double value = std::stod(text.s_str(), &pos);
    if (pos != text.size())
        throw CESL::Invalid_Argument("numeric_convert: trailing characters");
    return static_cast<T>(value);
}

inline bool parse_bool(const String& text)
{
    String lower = text;
    for (char& c : lower)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (lower == "true" || lower == "1" || lower == "yes" || lower == "on") return true;
    if (lower == "false" || lower == "0" || lower == "no" || lower == "off") return false;
    throw CESL::Invalid_Argument("numeric_convert: invalid boolean");
}

template <class T>
String to_string(T value)
{
    std::ostringstream oss;
    oss << value;
    return String(oss.str());
}

// Safe check without exceptions.
template <class T>
requires std::is_integral_v<T>
bool try_parse_int(const String& text, T& out, int base = 10) noexcept
{
    try { out = parse_int<T>(text, base); return true; }
    catch (...) { return false; }
}

} // namespace numeric_convert
} // namespace CESL

#endif // CESL_STRING_NUMERIC_CONVERT_H_
