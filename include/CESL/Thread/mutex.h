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

// <CESL/Thread/mutex.h> — mutex helpers: timed locking, scoped locks and dual lock
#ifndef CESL_THREAD_MUTEX_H_
#define CESL_THREAD_MUTEX_H_

#include <CESL/Config.h>
#include <mutex>
#include <chrono>
#include <stdexcept>

namespace CESL {
namespace thread {

using Mutex = std::mutex;
using TimedMutex = std::timed_mutex;
using RecursiveMutex = std::recursive_mutex;
using LockGuard = std::lock_guard<std::mutex>;
using UniqueLock = std::unique_lock<std::mutex>;

// Try to acquire both mutexes without deadlock; returns true on success.
template <class A, class B>
bool try_lock_both(A& a, B& b) noexcept
{
    std::unique_lock<A> la(a, std::try_to_lock);
    if (!la.owns_lock()) return false;
    std::unique_lock<B> lb(b, std::try_to_lock);
    if (!lb.owns_lock()) return false;
    la.release();
    lb.release();
    return true;
}

// Timed lock helper that reports whether the lock was acquired.
template <class Rep, class Period>
bool lock_for(TimedMutex& m, std::chrono::duration<Rep, Period> timeout,
    std::unique_lock<TimedMutex>& guard)
{
    guard = std::unique_lock<TimedMutex>(m, std::defer_lock);
    return guard.try_lock_for(timeout);
}

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_MUTEX_H_
