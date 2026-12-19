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

#ifndef CESL_ASYNC_H_
#define CESL_ASYNC_H_

#include "cppString.h"

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <queue>
#include <tuple>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace CESL::async {

// =====================================================================
//  async — a small fixed-size thread pool and lambda-friendly helpers.
//
//  ThreadPool submits any callable (free function, lambda, functor) and
//  returns a std::future for its result. Exceptions thrown by a task are
//  captured by the future. Destruction drains the queue and joins every
//  worker. No third-party dependencies.
// =====================================================================

class CESL_EXPORT ThreadPool
{
public:
    // Creates a pool with a given number of workers. A count of 0 means
    // hardware_concurrency (at least one).
    explicit ThreadPool(std::size_t workers = 0);
    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;

    // Enqueues a callable; returns a future for its result.
    template <class F, class... Args>
    auto submit(F&& fn, Args&&... args)
        -> std::future<std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>>
    {
        using Result = std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>;
        std::packaged_task<Result()> task(
            [fn = std::forward<F>(fn),
             tuple = std::make_tuple(std::forward<Args>(args)...)]() mutable {
                return std::apply(fn, std::move(tuple));
            });
        std::future<Result> future = task.get_future();
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (m_stopping)
                throw CESL::Invalid_Operation("async: thread pool is stopping");
            // packaged_task is move-only; wrap it so std::function can copy.
            m_tasks.emplace([task = std::make_shared<std::packaged_task<Result()>>(
                std::move(task))]() mutable { (*task)(); });
        }
        m_cv.notify_one();
        return future;
    }

    // Fire-and-forget variant (discards the result).
    template <class F, class... Args>
    void post(F&& fn, Args&&... args)
    {
        (void)submit(std::forward<F>(fn), std::forward<Args>(args)...);
    }

    [[nodiscard]] std::size_t worker_count() const noexcept { return m_workers.size(); }
    [[nodiscard]] std::size_t pending() const;
    [[nodiscard]] bool stopping() const noexcept;

    // Waits until all queued tasks have been picked up and finished.
    void wait_idle();

    // Stops accepting tasks and joins all workers. Idempotent.
    void shutdown();

private:
    void worker_loop();

    std::vector<std::thread> m_workers{};
    std::queue<std::function<void()>> m_tasks{};
    mutable std::mutex m_mutex{};
    std::condition_variable m_cv{};
    std::condition_variable m_idle_cv{};
    bool m_stopping = false;
    std::size_t m_active = 0;
};

// Runs a callable asynchronously through a short-lived pool of one
// worker. The returned future owns the pool's lifetime.
template <class F, class... Args>
auto spawn(F&& fn, Args&&... args)
    -> std::future<std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>>
{
    using Result = std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>;
    auto pool = std::make_shared<ThreadPool>(1);
    return pool->submit([pool, fn = std::forward<F>(fn),
        tuple = std::make_tuple(std::forward<Args>(args)...)]() mutable {
        return std::apply(fn, std::move(tuple));
    });
}

// Parallel for over an index range [0, count). Each chunk is submitted
// to the pool as one lambda; the function returns when all finish.
// A chunk_size of 0 is rejected with Invalid_Argument.
void parallel_for(std::size_t count, const std::function<void(std::size_t)>& fn,
    std::size_t workers = 0, std::size_t chunk_size = 1);

// Parallel transform: applies fn to every element of `items` using the
// pool, preserving input order in the result. `fn` must be copyable.
template <class T, class F>
std::vector<std::invoke_result_t<F, const T&>> parallel_transform(
    const std::vector<T>& items, F fn, std::size_t workers = 0)
{
    using Result = std::invoke_result_t<F, const T&>;
    ThreadPool pool(workers);
    std::vector<std::future<Result>> futures;
    futures.reserve(items.size());
    for (const T& item : items)
        futures.push_back(pool.submit([&fn, &item] { return fn(item); }));
    std::vector<Result> result;
    result.reserve(futures.size());
    for (auto& future : futures) result.push_back(future.get());
    return result;
}

// Waits for every future in the vector and propagates the first exception.
inline void wait_all(std::vector<std::future<void>>& futures)
{
    for (auto& future : futures) future.get();
}

// Composes callables left-to-right: pipe(f, g)(x) == g(f(x)).
template <class F, class G>
auto pipe(F&& f, G&& g)
{
    return [f = std::forward<F>(f), g = std::forward<G>(g)](auto&& value)
        -> decltype(g(f(std::forward<decltype(value)>(value)))) {
        return g(f(std::forward<decltype(value)>(value)));
    };
}

// Repeatedly applies a callable n times: times(f, n)(x).
template <class F>
auto times(F&& fn, std::size_t n)
{
    return [fn = std::forward<F>(fn), n](auto value) mutable {
        for (std::size_t i = 0; i < n; ++i)
            value = fn(value);
        return value;
    };
}

} // namespace CESL::async

#endif // CESL_ASYNC_H_
