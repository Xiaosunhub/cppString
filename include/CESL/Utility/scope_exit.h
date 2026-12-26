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

// <CESL/Utility/scope_exit.h> — scope exit / success / failure guards
#ifndef CESL_UTILITY_SCOPE_EXIT_H_
#define CESL_UTILITY_SCOPE_EXIT_H_

#include <CESL/Memory/scope_guard.h>
#include <utility>

namespace CESL {
namespace utility {

using CESL::memory::ScopeGuard;

template <class F>
ScopeGuard scope_exit(F&& fn)
{ return CESL::memory::make_scope_guard(std::forward<F>(fn)); }

// Executes fn only when no exception is in flight at scope exit.
class ScopeSuccess {
public:
    explicit ScopeSuccess(std::function<void()> fn) noexcept : m_fn(std::move(fn)) {}
    ~ScopeSuccess() noexcept(false)
    {
        if (std::uncaught_exceptions() == m_uncaught && m_fn) m_fn();
    }
    void dismiss() noexcept { m_fn = nullptr; }
private:
    std::function<void()> m_fn;
    int m_uncaught = std::uncaught_exceptions();
};

// Executes fn only when an exception is in flight at scope exit.
class ScopeFailure {
public:
    explicit ScopeFailure(std::function<void()> fn) noexcept : m_fn(std::move(fn)) {}
    ~ScopeFailure()
    {
        if (std::uncaught_exceptions() > m_uncaught && m_fn) m_fn();
    }
    void dismiss() noexcept { m_fn = nullptr; }
private:
    std::function<void()> m_fn;
    int m_uncaught = std::uncaught_exceptions();
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_SCOPE_EXIT_H_
