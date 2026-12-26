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

// <CESL/Time/timezone.h> — timezone offset and UTC conversion helpers
#ifndef CESL_TIME_TIMEZONE_H_
#define CESL_TIME_TIMEZONE_H_

#include <CESL/Config.h>
#include <chrono>
#include <ctime>
#include <cstdio>

namespace CESL {
namespace time {

// Returns local UTC offset in minutes at the given system time.
inline int local_utc_offset_minutes(std::chrono::system_clock::time_point tp =
    std::chrono::system_clock::now())
{
    const std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &t);
#else
    localtime_r(&t, &local);
#endif
    std::tm utc{};
#ifdef _WIN32
    gmtime_s(&utc, &t);
#else
    gmtime_r(&t, &utc);
#endif
    const long delta = static_cast<long>(
        (local.tm_year - utc.tm_year) * 525600 +
        (local.tm_yday - utc.tm_yday) * 1440 +
        (local.tm_hour - utc.tm_hour) * 60 +
        (local.tm_min - utc.tm_min));
    return static_cast<int>(delta);
}

inline std::string format_utc_offset(int minutes)
{
    const bool neg = minutes < 0;
    const int abs_m = neg ? -minutes : minutes;
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%c%02d:%02d", neg ? '-' : '+',
                  abs_m / 60, abs_m % 60);
    return buf;
}

} // namespace time
} // namespace CESL

#endif // CESL_TIME_TIMEZONE_H_
