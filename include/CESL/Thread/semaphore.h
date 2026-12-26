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

// <CESL/Thread/semaphore.h> — counting semaphore (reuses CESL/Thread/thread.h)
#ifndef CESL_THREAD_SEMAPHORE_H_
#define CESL_THREAD_SEMAPHORE_H_

#include <CESL/Thread/thread.h>
#include <chrono>
#include <CESL/String/cppString.h>

namespace CESL {
namespace thread {

using CESL::thread::Semaphore;

// RAII permit acquisition: acquires on construction, releases on destruction.
class SemaphoreGuard {
public:
    explicit SemaphoreGuard(Semaphore& sem, std::ptrdiff_t n = 1)
        : m_sem(&sem), m_n(n)
    {
        if (n <= 0)
            throw CESL::Invalid_Argument("thread: semaphore acquire must be positive");
        for (std::ptrdiff_t i = 0; i < n; ++i) m_sem->acquire();
    }
    ~SemaphoreGuard() { if (m_sem) m_sem->release(m_n); }
    SemaphoreGuard(const SemaphoreGuard&) = delete;
    SemaphoreGuard& operator=(const SemaphoreGuard&) = delete;
private:
    Semaphore* m_sem;
    std::ptrdiff_t m_n;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_SEMAPHORE_H_
