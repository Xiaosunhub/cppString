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

// <CESL/Thread/shared_mutex.h> — shared (reader/writer) locking helpers
#ifndef CESL_THREAD_SHARED_MUTEX_H_
#define CESL_THREAD_SHARED_MUTEX_H_

#include <CESL/Config.h>
#include <shared_mutex>
#include <mutex>

namespace CESL {
namespace thread {

using SharedMutex = std::shared_mutex;
using SharedLock = std::shared_lock<std::shared_mutex>;
using UniqueSharedLock = std::unique_lock<std::shared_mutex>;

// RAII shared lock with non-blocking acquisition option.
class ReadLock {
public:
    explicit ReadLock(SharedMutex& m) : m_lock(m) {}
    explicit ReadLock(SharedMutex& m, std::defer_lock_t) : m_lock(m, std::defer_lock) {}
    bool try_lock() { return m_lock.try_lock(); }
    bool owns_lock() const noexcept { return m_lock.owns_lock(); }
    void unlock() { m_lock.unlock(); }
private:
    SharedLock m_lock;
};

class WriteLock {
public:
    explicit WriteLock(SharedMutex& m) : m_lock(m) {}
    explicit WriteLock(SharedMutex& m, std::defer_lock_t) : m_lock(m, std::defer_lock) {}
    bool try_lock() { return m_lock.try_lock(); }
    bool owns_lock() const noexcept { return m_lock.owns_lock(); }
    void unlock() { m_lock.unlock(); }
private:
    UniqueSharedLock m_lock;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_SHARED_MUTEX_H_
