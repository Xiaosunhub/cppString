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

#ifndef CESL_THREAD_H_
#define CESL_THREAD_H_

#include "cppString.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <mutex>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace CESL::thread {

// =====================================================================
//  thread — low-level synchronisation primitives and scoped helpers.
//
//  This module is the reference layout for every CESL/XXX/XX.h header:
//    * SPDX + MIT notice, one include guard, one flat namespace.
//    * A module banner describing ownership and error policy.
//    * Public types first, then free functions, then inline helpers.
//    * Every ctor validates its arguments and throws CESL::Invalid_Argument
//      on impossible values; every wait/try* is bounds- and timeout-safe.
//
//  All primitives are header-only. Nothing here depends on third-party
//  code; only the C++23 standard library and CESL::String are used.
//  Errors throw CESL exceptions with a "thread: " prefix.
// =====================================================================

// ---- constants & type aliases ---------------------------------------

// Number of hardware threads, clamped to at least one. Unlike
// std::thread::hardware_concurrency this never reports 0 on odd hosts.
inline unsigned hardware_threads() noexcept
{
    const unsigned n = std::thread::hardware_concurrency();
    return n == 0 ? 1u : n;
}

using clock_type = std::chrono::steady_clock;
using duration_type = clock_type::duration;
using time_point = clock_type::time_point;
using id_type = std::thread::id;

// ---- SpinLock --------------------------------------------------------
// A non-recursive spin lock for very short critical sections. NOT fair
// and NOT suitable for long work; use std::mutex in that case.
class SpinLock
{
public:
    SpinLock() noexcept = default;
    SpinLock(const SpinLock&) = delete;
    SpinLock& operator=(const SpinLock&) = delete;

    void lock() noexcept
    {
        while (m_flag.test_and_set(std::memory_order_acquire))
        {
            while (m_flag.test(std::memory_order_relaxed))
                std::this_thread::yield();
        }
    }
    [[nodiscard]] bool try_lock() noexcept
    { return !m_flag.test_and_set(std::memory_order_acquire); }
    void unlock() noexcept { m_flag.clear(std::memory_order_release); }

private:
    std::atomic_flag m_flag = ATOMIC_FLAG_INIT;
};

// ---- Latch -----------------------------------------------------------
// A one-shot countdown gate. count_down() never blocks; wait() blocks
// until the counter reaches zero. The counter cannot be reset.
class Latch
{
public:
    explicit Latch(std::ptrdiff_t count)
        : m_count(count)
    {
        if (count < 0)
            throw CESL::Invalid_Argument("thread: latch count must be non-negative");
    }

    Latch(const Latch&) = delete;
    Latch& operator=(const Latch&) = delete;

    void count_down(std::ptrdiff_t n = 1)
    {
        if (n <= 0)
            throw CESL::Invalid_Argument("thread: latch decrement must be positive");
        std::lock_guard<std::mutex> lock(m_mutex);
        // Reject over-counting instead of driving the counter negative: a
        // latch is one-shot, so a second count_down past zero is a caller bug.
        if (m_count < n)
            throw CESL::Invalid_Argument("thread: latch count would drop below zero");
        m_count -= n;
        if (m_count == 0) m_cv.notify_all();
    }

    [[nodiscard]] bool is_ready() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_count <= 0;
    }

    void wait()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return m_count <= 0; });
    }

    template <class Rep, class Period>
    bool wait_for(const std::chrono::duration<Rep, Period>& timeout)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        return m_cv.wait_for(lock, timeout, [this] { return m_count <= 0; });
    }

    [[nodiscard]] std::ptrdiff_t remaining() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_count > 0 ? m_count : 0;
    }

private:
    mutable std::mutex m_mutex{};
    std::condition_variable m_cv{};
    std::ptrdiff_t m_count;
};

// ---- Barrier ---------------------------------------------------------
// A reusable N-party barrier. Each arrival blocks until N parties have
// arrived, then all are released and a new generation begins.
class Barrier
{
public:
    explicit Barrier(std::size_t parties)
        : m_parties(parties), m_waiting(0), m_generation(0)
    {
        if (parties == 0)
            throw CESL::Invalid_Argument("thread: barrier needs at least one party");
    }

    Barrier(const Barrier&) = delete;
    Barrier& operator=(const Barrier&) = delete;

    // Blocks until the generation completes. Returns the generation
    // number that was just completed (the last arriving party sees the
    // callback run exactly once per generation).
    std::size_t arrive_and_wait()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        const std::size_t generation = m_generation;
        if (++m_waiting == m_parties)
        {
            m_waiting = 0;
            ++m_generation;
            m_cv.notify_all();
            return generation;
        }
        m_cv.wait(lock, [this, generation] { return generation != m_generation; });
        return generation;
    }

    [[nodiscard]] std::size_t parties() const noexcept { return m_parties; }
    [[nodiscard]] std::size_t generation() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_generation;
    }

private:
    const std::size_t m_parties;
    mutable std::mutex m_mutex{};
    std::condition_variable m_cv{};
    std::size_t m_waiting;
    std::size_t m_generation;
};

// ---- Semaphore -------------------------------------------------------
// A counting semaphore with a caller-defined maximum. acquire() blocks
// while the counter is zero; try_acquire* never block.
class Semaphore
{
public:
    explicit Semaphore(std::size_t initial = 0,
        std::size_t maximum = static_cast<std::size_t>(-1))
        : m_count(initial), m_maximum(maximum)
    {
        if (initial > maximum)
            throw CESL::Invalid_Argument("thread: semaphore initial exceeds maximum");
    }

    Semaphore(const Semaphore&) = delete;
    Semaphore& operator=(const Semaphore&) = delete;

    void acquire()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return m_count > 0; });
        --m_count;
    }

    [[nodiscard]] bool try_acquire()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_count == 0) return false;
        --m_count;
        return true;
    }

    template <class Rep, class Period>
    bool try_acquire_for(const std::chrono::duration<Rep, Period>& timeout)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (!m_cv.wait_for(lock, timeout, [this] { return m_count > 0; }))
            return false;
        --m_count;
        return true;
    }

    // Releases n permits. Throws when the maximum would be exceeded.
    void release(std::size_t n = 1)
    {
        if (n == 0)
            throw CESL::Invalid_Argument("thread: semaphore release must be positive");
        std::lock_guard<std::mutex> lock(m_mutex);
        // Compare without unsigned wraparound: m_maximum - n underflows when
        // n > maximum, which used to let oversized releases through.
        if (n > m_maximum - m_count)
            throw CESL::Invalid_Argument("thread: semaphore maximum exceeded");
        m_count += n;
        m_cv.notify_all();
    }

    [[nodiscard]] std::size_t available() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_count;
    }

private:
    mutable std::mutex m_mutex{};
    std::condition_variable m_cv{};
    std::size_t m_count;
    const std::size_t m_maximum;
};

// ---- ScopedThread ----------------------------------------------------
// Move-only RAII wrapper that always joins on destruction. A live
// ScopedThread that is destroyed from its own thread would deadlock, so
// move assignment joins the previous thread first (never detached).
class ScopedThread
{
public:
    ScopedThread() noexcept = default;
    explicit ScopedThread(std::thread thread) noexcept
        : m_thread(std::move(thread)) {}

    // Convenience: build the underlying std::thread directly from a
    // callable plus arguments. std::thread is not itself invocable, so
    // this overload never competes with the std::thread constructor.
    template <class Fn, class... Args>
        requires std::invocable<std::decay_t<Fn>, std::decay_t<Args>...>
    explicit ScopedThread(Fn&& fn, Args&&... args)
        : m_thread(std::forward<Fn>(fn), std::forward<Args>(args)...) {}

    ~ScopedThread() { join(); }

    ScopedThread(const ScopedThread&) = delete;
    ScopedThread& operator=(const ScopedThread&) = delete;

    ScopedThread(ScopedThread&& other) noexcept
        : m_thread(std::move(other.m_thread)) {}

    ScopedThread& operator=(ScopedThread&& other) noexcept
    {
        if (this != &other)
        {
            join();
            m_thread = std::move(other.m_thread);
        }
        return *this;
    }

    void join()
    {
        if (m_thread.joinable()) m_thread.join();
    }

    [[nodiscard]] bool joinable() const noexcept { return m_thread.joinable(); }
    [[nodiscard]] id_type get_id() const noexcept { return m_thread.get_id(); }

private:
    std::thread m_thread{};
};

// ---- free helpers ----------------------------------------------------

// Runs every callable on its own scoped thread, then joins them all.
// Exceptions propagate through the returned futures.
template <class... Fs>
void parallel_invoke(Fs&&... fns)
{
    std::vector<std::future<void>> futures;
    futures.reserve(sizeof...(Fs));
    (
        futures.push_back(std::async(std::launch::async,
            [f = std::forward<Fs>(fns)]() mutable { std::invoke(f); })),
        ...);
    for (auto& future : futures) future.get();
}

// Yields the rest of the current time slice.
inline void yield_now() noexcept { std::this_thread::yield(); }

// Sleeps for at least the given duration.
template <class Rep, class Period>
void sleep_for(const std::chrono::duration<Rep, Period>& duration)
{
    std::this_thread::sleep_for(duration);
}

} // namespace CESL::thread

#endif // CESL_THREAD_H_
