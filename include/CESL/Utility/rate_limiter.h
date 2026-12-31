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

// <CESL/Utility/rate_limiter.h> — thread-safe token-bucket rate limiter
#ifndef CESL_UTILITY_RATE_LIMITER_H_
#define CESL_UTILITY_RATE_LIMITER_H_

#include <CESL/Config.h>
#include <CESL/String/cppString.h>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <algorithm>
#include <thread>

namespace CESL {
namespace utility {

// Classic token bucket: starts full, refills continuously at refill_per_second
// and never exceeds capacity. All methods are thread-safe.
class TokenBucket {
public:
    TokenBucket(double capacity, double refill_per_second)
    {
        if (!(capacity > 0.0))
            throw CESL::Invalid_Argument("utility: capacity must be positive");
        if (!(refill_per_second >= 0.0))
            throw CESL::Invalid_Argument("utility: refill rate must be non-negative");
        m_capacity = capacity;
        m_rate = refill_per_second;
        m_tokens = capacity;
        m_last = std::chrono::steady_clock::now();
    }

    // Consumes tokens immediately when available; returns false otherwise.
    bool try_consume(double tokens = 1.0)
    {
        require_positive(tokens);
        std::lock_guard<std::mutex> lock(m_mutex);
        refill_locked();
        if (m_tokens < tokens) return false;
        m_tokens -= tokens;
        return true;
    }

    // Blocks until enough tokens have accumulated. Rejects requests larger
    // than the bucket capacity, which could otherwise never be satisfied.
    void consume(double tokens = 1.0)
    {
        require_positive(tokens);
        if (tokens > m_capacity)
            throw CESL::Invalid_Argument("utility: request exceeds bucket capacity");
        std::unique_lock<std::mutex> lock(m_mutex);
        m_ready.wait(lock, [&] {
            refill_locked();
            return m_tokens >= tokens;
        });
        m_tokens -= tokens;
    }

    // Current token estimate (after applying pending refill).
    double tokens() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        refill_locked();
        return m_tokens;
    }

    double capacity() const noexcept { return m_capacity; }
    double rate() const noexcept { return m_rate; }

    // Adjusts the refill rate; already accumulated tokens are kept.
    void set_rate(double refill_per_second)
    {
        if (!(refill_per_second >= 0.0))
            throw CESL::Invalid_Argument("utility: refill rate must be non-negative");
        std::lock_guard<std::mutex> lock(m_mutex);
        refill_locked();
        m_rate = refill_per_second;
        m_ready.notify_all();
    }

    // Manually sets the token level (clamped to [0, capacity]).
    void reset(double tokens)
    {
        if (!(tokens >= 0.0))
            throw CESL::Invalid_Argument("utility: token level must be non-negative");
        std::lock_guard<std::mutex> lock(m_mutex);
        m_tokens = std::min(tokens, m_capacity);
        m_last = std::chrono::steady_clock::now();
        m_ready.notify_all();
    }

private:
    static void require_positive(double tokens)
    {
        if (!(tokens > 0.0))
            throw CESL::Invalid_Argument("utility: token amount must be positive");
    }

    void refill_locked() const
    {
        const auto now = std::chrono::steady_clock::now();
        const double seconds = std::chrono::duration<double>(now - m_last).count();
        if (seconds > 0.0 && m_rate > 0.0 && m_tokens < m_capacity)
            m_tokens = std::min(m_capacity, m_tokens + seconds * m_rate);
        m_last = now;
    }

    double m_capacity = 1.0;
    double m_rate = 0.0;
    mutable double m_tokens = 1.0;
    mutable std::chrono::steady_clock::time_point m_last;
    mutable std::mutex m_mutex;
    std::condition_variable m_ready;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_RATE_LIMITER_H_
