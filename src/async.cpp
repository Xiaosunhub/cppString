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

#include "async.h"

namespace CESL::async {

ThreadPool::ThreadPool(std::size_t workers)
{
    if (workers == 0)
    {
        const unsigned hardware = std::thread::hardware_concurrency();
        workers = hardware == 0 ? 2 : static_cast<std::size_t>(hardware);
    }
    m_workers.reserve(workers);
    for (std::size_t i = 0; i < workers; ++i)
        m_workers.emplace_back([this] { worker_loop(); });
}

ThreadPool::~ThreadPool()
{
    shutdown();
}

void ThreadPool::worker_loop()
{
    for (;;)
    {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_cv.wait(lock, [this] { return m_stopping || !m_tasks.empty(); });
            if (m_stopping && m_tasks.empty())
                return;
            task = std::move(m_tasks.front());
            m_tasks.pop();
            ++m_active;
        }

        try { task(); }
        catch (...) { /* packaged_task captures the exception in its future */ }

        {
            std::lock_guard<std::mutex> lock(m_mutex);
            --m_active;
            if (m_tasks.empty() && m_active == 0)
                m_idle_cv.notify_all();
        }
    }
}

std::size_t ThreadPool::pending() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_tasks.size();
}

bool ThreadPool::stopping() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_stopping;
}

void ThreadPool::wait_idle()
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_idle_cv.wait(lock, [this] { return m_tasks.empty() && m_active == 0; });
}

void ThreadPool::shutdown()
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_stopping)
            return;
        m_stopping = true;
    }
    m_cv.notify_all();
    for (std::thread& worker : m_workers)
    {
        if (worker.joinable())
            worker.join();
    }
    m_workers.clear();
}

void parallel_for(std::size_t count, const std::function<void(std::size_t)>& fn,
    std::size_t workers, std::size_t chunk_size)
{
    if (count == 0)
        return;
    if (chunk_size == 0)
        chunk_size = 1;

    ThreadPool pool(workers);
    std::vector<std::future<void>> futures;
    futures.reserve((count + chunk_size - 1) / chunk_size);

    for (std::size_t begin = 0; begin < count; begin += chunk_size)
    {
        const std::size_t end = std::min(begin + chunk_size, count);
        futures.push_back(pool.submit([begin, end, &fn] {
            for (std::size_t i = begin; i < end; ++i)
                fn(i);
        }));
    }
    for (auto& future : futures)
        future.get();
}

} // namespace CESL::async
