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

// <CESL/Test/test_case.h> — lightweight test case and assertion counter
#ifndef CESL_TEST_TEST_CASE_H_
#define CESL_TEST_TEST_CASE_H_

#include <CESL/Config.h>
#include <string>
#include <vector>
#include <functional>
#include <cstddef>

namespace CESL {
namespace test {

struct Assertion {
    bool passed = false;
    std::string name;
    std::string file;
    int line = 0;
};

class TestCase {
public:
    TestCase(std::string name, std::function<void()> body)
        : m_name(std::move(name)), m_body(std::move(body)) {}
    void run()
    {
        const std::size_t before = s_assertions.size();
        m_body();
        for (std::size_t i = before; i < s_assertions.size(); ++i)
            if (!s_assertions[i].passed) ++m_failed;
        m_passed = s_assertions.size() - before - m_failed;
    }
    const std::string& name() const noexcept { return m_name; }
    std::size_t passed() const noexcept { return m_passed; }
    std::size_t failed() const noexcept { return m_failed; }
    static std::vector<Assertion>& assertions() { return s_assertions; }
    static std::size_t& current_failures_ref() { return s_failures; }
private:
    std::string m_name;
    std::function<void()> m_body;
    std::size_t m_passed = 0, m_failed = 0;
    static inline std::vector<Assertion> s_assertions{};
    static inline std::size_t s_failures = 0;
};

} // namespace test
} // namespace CESL

#endif // CESL_TEST_TEST_CASE_H_
