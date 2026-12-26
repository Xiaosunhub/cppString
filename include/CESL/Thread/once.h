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

// <CESL/Thread/once.h> — call_once helpers and thread-safe lazy initialization
#ifndef CESL_THREAD_ONCE_H_
#define CESL_THREAD_ONCE_H_

#include <CESL/Config.h>
#include <mutex>
#include <optional>
#include <functional>
#include <utility>
#include <CESL/String/cppString.h>

namespace CESL {
namespace thread {

// Thread-safe lazily constructed value; factory runs at most once.
template <class T>
class LazyValue {
public:
    LazyValue() = default;
    explicit LazyValue(std::function<T()> factory)
        : m_factory(std::move(factory)) {}

    T& get()
    {
        std::call_once(m_once, [this] {
            if (!m_factory)
                throw CESL::Invalid_Operation("thread: LazyValue has no factory");
            m_value.emplace(m_factory());
        });
        return *m_value;
    }
    const T& get() const
    {
        std::call_once(m_once, [this] {
            if (!m_factory)
                throw CESL::Invalid_Operation("thread: LazyValue has no factory");
            m_value.emplace(m_factory());
        });
        return *m_value;
    }
    bool initialized() const noexcept { return m_value.has_value(); }
private:
    mutable std::once_flag m_once;
    mutable std::optional<T> m_value;
    std::function<T()> m_factory;
};

} // namespace thread
} // namespace CESL

#endif // CESL_THREAD_ONCE_H_
