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

// <CESL/Thread/latch.h> — one-shot countdown latch (reuses CESL/Thread/thread.h)
#ifndef CESL_THREAD_LATCH_H_
#define CESL_THREAD_LATCH_H_

#include <CESL/Thread/thread.h>
#include <chrono>

namespace CESL {
namespace thread {

using CESL::thread::Latch;

// Wait for a latch up to timeout; returns true if the count reached zero.
template <class Rep, class Period>
bool wait_for(Latch& latch, std::chrono::duration<Rep, Period> timeout)
{
    return latch.wait_for(timeout);
}

// RAII helper that counts down exactly once on scope exit.
class LatchGuard {
public:
    explicit LatchGuard(Latch& latch, std::ptrdiff_t n = 1) noexcept
        : m_latch(&latch), m_n(n) {}
    ~LatchGuard() { if (m_latch) m_latch->count_down(m_n); }
    LatchGuard(const LatchGuard&) = delete;
    LatchGuard& operator=(const LatchGuard&) = delete;
    void dismiss() noexcept { m_latch = nullptr; }
private:
    Latch* m_latch;
    std::ptrdiff_t m_n;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_LATCH_H_
