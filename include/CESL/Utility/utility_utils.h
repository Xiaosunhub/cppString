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

// <CESL/Utility/utility_utils.h> — misc utility helpers: clamp, retry, once, digest
#ifndef CESL_UTILITY_UTILITY_UTILS_H_
#define CESL_UTILITY_UTILITY_UTILS_H_

#include <CESL/Config.h>
#include <algorithm>
#include <functional>
#include <chrono>
#include <thread>
#include <CESL/String/cppString.h>

namespace CESL {
namespace utility {

template <class T>
constexpr T clamp(T v, T lo, T hi)
{
    if (lo > hi) throw CESL::Invalid_Argument("utility: lo > hi");
    return std::clamp(v, lo, hi);
}

// Runs fn up to attempts times until it returns true; returns success flag.
template <class F>
bool retry(unsigned attempts, F&& fn)
{
    if (attempts == 0) return false;
    for (unsigned i = 0; i < attempts; ++i)
        if (fn()) return true;
    return false;
}

// Invokes a callable exactly once in a thread-safe manner.
template <class F>
class Once {
public:
    explicit Once(F fn) : m_fn(std::move(fn)) {}
    void operator()()
    {
        std::call_once(m_flag, [this] { m_fn(); });
    }
private:
    std::once_flag m_flag;
    F m_fn;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_UTILITY_UTILS_H_
