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

// <CESL/Thread/async_task.h> — async task submission helpers on top of ThreadPool
#ifndef CESL_THREAD_ASYNC_TASK_H_
#define CESL_THREAD_ASYNC_TASK_H_

#include <CESL/Thread/async.h>
#include <future>
#include <atomic>
#include <functional>

namespace CESL {
namespace thread {

using CESL::async::ThreadPool;
using CESL::async::parallel_for;
using CESL::async::parallel_transform;
using CESL::async::wait_all;
using CESL::async::spawn;

// A cancellable async action: cancellation is cooperative via flag.
class AsyncTask {
public:
    explicit AsyncTask(std::shared_ptr<std::atomic<bool>> flag = nullptr)
        : m_cancel(flag ? std::move(flag) : std::make_shared<std::atomic<bool>>(false)) {}
    void cancel() noexcept { m_cancel->store(true); }
    bool cancelled() const noexcept { return m_cancel->load(); }
    void reset() noexcept { m_cancel->store(false); }
    std::shared_ptr<std::atomic<bool>> token() const noexcept { return m_cancel; }
private:
    std::shared_ptr<std::atomic<bool>> m_cancel;
};

template <class F>
auto launch(ThreadPool& pool, F&& fn)
    -> std::future<std::invoke_result_t<F>>
{
    return pool.submit(std::forward<F>(fn));
}

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_ASYNC_TASK_H_
