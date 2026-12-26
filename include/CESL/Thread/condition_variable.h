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

// <CESL/Thread/condition_variable.h> — condition variable wait helpers with timeout status
#ifndef CESL_THREAD_CONDITION_VARIABLE_H_
#define CESL_THREAD_CONDITION_VARIABLE_H_

#include <CESL/Config.h>
#include <condition_variable>
#include <mutex>
#include <chrono>

namespace CESL {
namespace thread {

using ConditionVariable = std::condition_variable;
using ConditionVariableAny = std::condition_variable_any;

enum class WaitStatus { Ready, Timeout };

// Waits until predicate() or timeout; returns Ready/Timeout.
template <class Predicate, class Rep, class Period>
WaitStatus wait_for(ConditionVariable& cv, std::unique_lock<std::mutex>& lock,
    std::chrono::duration<Rep, Period> timeout, Predicate&& pred)
{
    return cv.wait_for(lock, timeout, std::forward<Predicate>(pred))
        ? WaitStatus::Ready : WaitStatus::Timeout;
}

template <class Predicate, class Rep, class Period>
WaitStatus wait_until(ConditionVariable& cv, std::unique_lock<std::mutex>& lock,
    std::chrono::steady_clock::time_point deadline, Predicate&& pred)
{
    return cv.wait_until(lock, deadline, std::forward<Predicate>(pred))
        ? WaitStatus::Ready : WaitStatus::Timeout;
}

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_CONDITION_VARIABLE_H_
