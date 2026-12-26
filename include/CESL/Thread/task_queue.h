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

// <CESL/Thread/task_queue.h> — bounded/unbounded blocking FIFO task queue
#ifndef CESL_THREAD_TASK_QUEUE_H_
#define CESL_THREAD_TASK_QUEUE_H_

#include <CESL/Config.h>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <cstddef>
#include <CESL/String/cppString.h>

namespace CESL {
namespace thread {

class TaskQueue {
public:
    explicit TaskQueue(std::size_t capacity = 0) : m_capacity(capacity) {}

    bool push(std::function<void()> task)
    {
        if (!task) throw CESL::Invalid_Argument("thread: empty task");
        std::unique_lock<std::mutex> lock(m_mutex);
        m_closed_cv.wait(lock, [this] {
            return m_closed || m_capacity == 0 || m_tasks.size() < m_capacity;
        });
        if (m_closed) return false;
        m_tasks.push_back(std::move(task));
        m_ready_cv.notify_one();
        return true;
    }

    bool pop(std::function<void()>& out)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_ready_cv.wait(lock, [this] { return !m_tasks.empty() || m_closed; });
        if (m_tasks.empty()) return false;
        out = std::move(m_tasks.front());
        m_tasks.pop_front();
        m_closed_cv.notify_one();
        return true;
    }

    bool try_pop(std::function<void()>& out)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_tasks.empty()) return false;
        out = std::move(m_tasks.front());
        m_tasks.pop_front();
        m_closed_cv.notify_one();
        return true;
    }

    void close()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_closed = true;
        m_ready_cv.notify_all();
        m_closed_cv.notify_all();
    }

    std::size_t size() const noexcept
    { std::lock_guard<std::mutex> lock(m_mutex); return m_tasks.size(); }
    bool empty() const noexcept { return size() == 0; }
    bool closed() const noexcept { return m_closed; }
    std::size_t capacity() const noexcept { return m_capacity; }

private:
    std::size_t m_capacity;
    std::deque<std::function<void()>> m_tasks;
    mutable std::mutex m_mutex;
    std::condition_variable m_ready_cv;
    std::condition_variable m_closed_cv;
    bool m_closed = false;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_TASK_QUEUE_H_
