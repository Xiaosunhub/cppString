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

// <CESL/Time/duration.h> — duration formatting and parsing helpers
#ifndef CESL_TIME_DURATION_H_
#define CESL_TIME_DURATION_H_

#include <CESL/Config.h>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <string>
#include <cstdio>
#include <CESL/String/cppString.h>

namespace CESL {
namespace time {

// Formats a duration as "HH:MM:SS" (or "DDd HH:MM:SS" when >= 1 day).
inline std::string format_hms(std::chrono::nanoseconds duration)
{
    const auto total = std::chrono::duration_cast<std::chrono::seconds>(duration).count();
    const bool negative = total < 0;
    unsigned long long s = negative
        ? static_cast<unsigned long long>(-(total + 1)) + 1ULL
        : static_cast<unsigned long long>(total);
    const unsigned long long days = s / 86400ULL;
    s %= 86400ULL;
    const unsigned hours = static_cast<unsigned>(s / 3600ULL);
    s %= 3600ULL;
    const unsigned mins = static_cast<unsigned>(s / 60ULL);
    const unsigned secs = static_cast<unsigned>(s % 60ULL);
    std::ostringstream oss;
    if (negative) oss << '-';
    if (days) oss << days << "d ";
    oss << std::setfill('0') << std::setw(2) << hours << ':'
        << std::setw(2) << mins << ':' << std::setw(2) << secs;
    return oss.str();
}

// Parses "HH:MM:SS" (optionally "[-]DDd HH:MM:SS") into nanoseconds.
// Strictly validates the whole string and rejects trailing garbage or overflow.
inline std::chrono::nanoseconds parse_hms(const std::string& text)
{
    std::size_t pos = 0;
    bool negative = false;
    if (pos < text.size() && text[pos] == '-') { negative = true; ++pos; }

    auto read_uint = [&](unsigned long long& out) {
        if (pos >= text.size() || text[pos] < '0' || text[pos] > '9')
            throw CESL::Invalid_Format("time: invalid HH:MM:SS duration");
        unsigned long long v = 0;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9')
        {
            const unsigned digit = static_cast<unsigned>(text[pos] - '0');
            if (v > (18446744073709551615ULL - digit) / 10ULL)
                throw CESL::Invalid_Format("time: duration field overflow");
            v = v * 10ULL + digit;
            ++pos;
        }
        out = v;
    };

    unsigned long long days = 0, h = 0, m = 0, s = 0;
    read_uint(h);
    if (pos < text.size() && text[pos] == 'd')
    {
        days = h;
        h = 0;
        ++pos;
        if (pos < text.size() && text[pos] == ' ') ++pos;
        read_uint(h);
    }
    if (pos >= text.size() || text[pos] != ':')
        throw CESL::Invalid_Format("time: invalid HH:MM:SS duration");
    ++pos;
    read_uint(m);
    if (pos >= text.size() || text[pos] != ':')
        throw CESL::Invalid_Format("time: invalid HH:MM:SS duration");
    ++pos;
    read_uint(s);
    if (pos != text.size())
        throw CESL::Invalid_Format("time: trailing characters in duration");
    if (m >= 60 || s >= 60 || h >= 24)
        throw CESL::Invalid_Argument("time: duration field out of range");

    constexpr unsigned long long max_seconds = 9223372036854775807ULL / 1000000000ULL;
    if (days > max_seconds / 86400ULL)
        throw CESL::Invalid_Argument("time: duration out of range");
    const unsigned long long rest = h * 3600ULL + m * 60ULL + s;
    const unsigned long long day_seconds = days * 86400ULL;
    if (day_seconds > max_seconds || rest > max_seconds - day_seconds)
        throw CESL::Invalid_Argument("time: duration out of range");

    auto ns = std::chrono::nanoseconds(static_cast<long long>((day_seconds + rest) * 1000000000ULL));
    return negative ? -ns : ns;
}

} // namespace time
} // namespace CESL

#endif // CESL_TIME_DURATION_H_
