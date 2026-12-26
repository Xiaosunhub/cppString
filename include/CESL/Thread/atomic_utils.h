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

// <CESL/Thread/atomic_utils.h> — atomic fetch-min / fetch-max / counter utilities
#ifndef CESL_THREAD_ATOMIC_UTILS_H_
#define CESL_THREAD_ATOMIC_UTILS_H_

#include <CESL/Config.h>
#include <atomic>
#include <limits>

namespace CESL {
namespace thread {

// Atomically saturates value toward the smaller/larger of current and update.
template <class T>
T fetch_min(std::atomic<T>& target, T value) noexcept
{
    T cur = target.load();
    while (value < cur && !target.compare_exchange_weak(cur, value)) {}
    return cur;
}

template <class T>
T fetch_max(std::atomic<T>& target, T value) noexcept
{
    T cur = target.load();
    while (cur < value && !target.compare_exchange_weak(cur, value)) {}
    return cur;
}

template <class T>
class AtomicCounter {
public:
    using value_type = T;
    explicit AtomicCounter(T initial = T{}) : m_value(initial) {}
    T increment(T delta = 1) noexcept { return m_value.fetch_add(delta) + delta; }
    T decrement(T delta = 1) noexcept { return m_value.fetch_sub(delta) - delta; }
    T load() const noexcept { return m_value.load(); }
    void store(T value) noexcept { m_value.store(value); }
    T exchange(T value) noexcept { return m_value.exchange(value); }
    bool is_zero() const noexcept { return load() == T{}; }
private:
    std::atomic<T> m_value;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_ATOMIC_UTILS_H_
