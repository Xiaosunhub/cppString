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

// <CESL/Utility/timer.h> — deadline timer with expiry queries
#ifndef CESL_UTILITY_TIMER_H_
#define CESL_UTILITY_TIMER_H_

#include <CESL/Config.h>
#include <chrono>

namespace CESL {
namespace utility {

class Timer {
public:
    template <class Rep, class Period>
    explicit Timer(std::chrono::duration<Rep, Period> duration)
        : m_deadline(std::chrono::steady_clock::now() + duration) {}
    bool expired() const noexcept { return std::chrono::steady_clock::now() >= m_deadline; }
    std::chrono::milliseconds remaining() const noexcept
    {
        const auto now = std::chrono::steady_clock::now();
        return now >= m_deadline ? std::chrono::milliseconds(0)
            : std::chrono::duration_cast<std::chrono::milliseconds>(m_deadline - now);
    }
    void reset(std::chrono::milliseconds duration)
    { m_deadline = std::chrono::steady_clock::now() + duration; }
private:
    std::chrono::steady_clock::time_point m_deadline;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_TIMER_H_
