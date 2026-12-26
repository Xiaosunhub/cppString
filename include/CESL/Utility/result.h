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

// <CESL/Utility/result.h> — expected-like Result<T, E> value-or-error container
#ifndef CESL_UTILITY_RESULT_H_
#define CESL_UTILITY_RESULT_H_

#include <CESL/Config.h>
#include <utility>
#include <stdexcept>
#include <string>
#include <CESL/String/cppString.h>

namespace CESL {
namespace utility {

template <class T, class E = std::string>
class Result {
public:
    static Result ok(T value) { return Result(std::move(value), true); }
    static Result err(E error) { return Result(std::move(error), false); }

    bool has_value() const noexcept { return m_ok; }
    explicit operator bool() const noexcept { return m_ok; }
    const T& value() const
    {
        if (!m_ok) throw CESL::Invalid_Operation("utility: Result has no value");
        return m_value;
    }
    T& value()
    {
        if (!m_ok) throw CESL::Invalid_Operation("utility: Result has no value");
        return m_value;
    }
    const E& error() const
    {
        if (m_ok) throw CESL::Invalid_Operation("utility: Result has no error");
        return m_error;
    }
    T value_or(T fallback) const noexcept { return m_ok ? m_value : std::move(fallback); }

private:
    Result(T value, bool ok) : m_ok(ok), m_value(std::move(value)) {}
    Result(E error, bool ok) : m_ok(ok), m_error(std::move(error)) {}
    bool m_ok = false;
    T m_value{};
    E m_error{};
};

template <class E = std::string>
class VoidResult {
public:
    static VoidResult ok() { VoidResult r; r.m_ok = true; return r; }
    static VoidResult err(E error)
    { VoidResult r; r.m_ok = false; r.m_error = std::move(error); return r; }
    bool has_value() const noexcept { return m_ok; }
    explicit operator bool() const noexcept { return m_ok; }
    const E& error() const { return m_error; }
private:
    bool m_ok = false;
    E m_error{};
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_RESULT_H_
