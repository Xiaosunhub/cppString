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

// <CESL/Thread/thread_utils.h> — thread identification, concurrency and sleep helpers
#ifndef CESL_THREAD_THREAD_UTILS_H_
#define CESL_THREAD_THREAD_UTILS_H_

#include <CESL/Config.h>
#include <thread>
#include <chrono>
#include <cstddef>

namespace CESL {
namespace thread {

// Safe hardware concurrency: always returns at least 1.
inline unsigned hardware_concurrency_safe() noexcept
{
    const unsigned n = std::thread::hardware_concurrency();
    return n == 0 ? 1u : n;
}

inline std::thread::id current_thread_id() noexcept { return std::this_thread::get_id(); }

inline void yield() noexcept { std::this_thread::yield(); }

template <class Rep, class Period>
void sleep_for(std::chrono::duration<Rep, Period> duration)
{ std::this_thread::sleep_for(duration); }

// Checks whether the calling thread can join the given thread.
inline bool can_join(const std::thread& t) noexcept
{ return t.joinable() && t.get_id() != std::this_thread::get_id(); }

// Joins if joinable, otherwise does nothing (safe cleanup helper).
inline void join_if_possible(std::thread& t) noexcept
{
    if (can_join(t)) { try { t.join(); } catch (...) {} }
}

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_THREAD_UTILS_H_
