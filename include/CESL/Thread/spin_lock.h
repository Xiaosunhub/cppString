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

// <CESL/Thread/spin_lock.h> — spin lock primitives and spin-wait helpers (reuses CESL/Thread/thread.h)
#ifndef CESL_THREAD_SPIN_LOCK_H_
#define CESL_THREAD_SPIN_LOCK_H_

#include <CESL/Thread/thread.h>
#include <atomic>
#include <chrono>

namespace CESL {
namespace thread {

using CESL::thread::SpinLock;

// Spin until predicate becomes true or timeout expires; returns predicate state.
template <class Predicate, class Rep, class Period>
bool spin_wait_for(Predicate&& pred,
    std::chrono::duration<Rep, Period> timeout)
{
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    while (!pred())
    {
        if (std::chrono::steady_clock::now() >= deadline) return pred();
        std::this_thread::yield();
    }
    return true;
}

// Single-owner spin guard with try-lock support.
class SpinGuard {
public:
    explicit SpinGuard(SpinLock& lock) noexcept : m_lock(&lock) { m_lock->lock(); }
    ~SpinGuard() { if (m_lock) m_lock->unlock(); }
    SpinGuard(const SpinGuard&) = delete;
    SpinGuard& operator=(const SpinGuard&) = delete;
    bool owns_lock() const noexcept { return m_lock != nullptr; }
private:
    SpinLock* m_lock;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_SPIN_LOCK_H_
