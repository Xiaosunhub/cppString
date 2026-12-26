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

// <CESL/Time/time_utils.h> — epoch helpers and scoped timing
#ifndef CESL_TIME_TIME_UTILS_H_
#define CESL_TIME_TIME_UTILS_H_

#include <CESL/Config.h>
#include <chrono>
#include <cstdint>

namespace CESL {
namespace time {

inline std::uint64_t unix_seconds() noexcept
{ return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::seconds>(
      std::chrono::system_clock::now().time_since_epoch()).count()); }

inline std::uint64_t unix_millis() noexcept
{ return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::system_clock::now().time_since_epoch()).count()); }

inline std::uint64_t steady_nanos() noexcept
{ return static_cast<std::uint64_t>(std::chrono::steady_clock::now()
      .time_since_epoch().count()); }

class ScopedTimer {
public:
    explicit ScopedTimer(std::chrono::nanoseconds& output) noexcept : m_output(&output) {}
    ~ScopedTimer()
    {
        *m_output = std::chrono::steady_clock::now() - m_start;
    }
private:
    std::chrono::steady_clock::time_point m_start = std::chrono::steady_clock::now();
    std::chrono::nanoseconds* m_output;
};

} // namespace time
} // namespace CESL

#endif // CESL_TIME_TIME_UTILS_H_
