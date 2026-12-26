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

// <CESL/Thread/barrier.h> — reusable thread barrier (reuses CESL/Thread/thread.h)
#ifndef CESL_THREAD_BARRIER_H_
#define CESL_THREAD_BARRIER_H_

#include <CESL/Thread/thread.h>
#include <functional>
#include <CESL/String/cppString.h>

namespace CESL {
namespace thread {

using CESL::thread::Barrier;

// Barrier with an optional completion action executed by the last arriving thread.
class CallbackBarrier {
public:
    CallbackBarrier(std::ptrdiff_t count, std::function<void()> action)
        : m_barrier(count), m_action(std::move(action))
    {
        if (count <= 0)
            throw CESL::Invalid_Argument("thread: barrier count must be positive");
    }
    void arrive_and_wait()
    {
        if (m_barrier.arrive_and_wait() && m_action) m_action();
    }
private:
    Barrier m_barrier;
    std::function<void()> m_action;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_BARRIER_H_
