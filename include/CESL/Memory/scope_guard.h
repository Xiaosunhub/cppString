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

// <CESL/Memory/scope_guard.h> — RAII scope guard executing an action on scope exit
#ifndef CESL_MEMORY_SCOPE_GUARD_H_
#define CESL_MEMORY_SCOPE_GUARD_H_

#include <CESL/Config.h>
#include <functional>
#include <utility>

namespace CESL {
namespace memory {

class ScopeGuard {
public:
    explicit ScopeGuard(std::function<void()> action) noexcept
        : m_action(std::move(action)) {}
    ~ScopeGuard() { if (m_active && m_action) m_action(); }
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
    ScopeGuard(ScopeGuard&& other) noexcept
        : m_action(std::move(other.m_action)), m_active(other.m_active)
    { other.m_active = false; }
    void dismiss() noexcept { m_active = false; }
    bool active() const noexcept { return m_active; }
private:
    std::function<void()> m_action;
    bool m_active = true;
};

template <class F>
ScopeGuard make_scope_guard(F&& action)
{ return ScopeGuard(std::forward<F>(action)); }

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_SCOPE_GUARD_H_
