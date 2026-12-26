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

// <CESL/Test/test_runner.h> — test registry and runner with summary output
#ifndef CESL_TEST_TEST_RUNNER_H_
#define CESL_TEST_TEST_RUNNER_H_

#include <CESL/Test/test_case.h>
#include <iostream>

namespace CESL {
namespace test {

class TestRunner {
public:
    static TestRunner& instance()
    {
        static TestRunner runner;
        return runner;
    }
    void add(const std::string& name, std::function<void()> body)
    { m_cases.emplace_back(name, std::move(body)); }
    int run_all()
    {
        std::size_t total_pass = 0, total_fail = 0;
        for (auto& test : m_cases)
        {
            test.run();
            total_pass += test.passed();
            total_fail += test.failed();
            std::cout << (test.failed() ? "[FAIL] " : "[PASS] ")
                      << test.name() << '\n';
        }
        std::cout << "CESL test summary: " << total_pass << " passed, "
                  << total_fail << " failed (" << m_cases.size() << " cases).\n";
        return total_fail == 0 ? 0 : 1;
    }
    std::size_t case_count() const noexcept { return m_cases.size(); }
    void clear() noexcept { m_cases.clear(); }
private:
    std::vector<TestCase> m_cases;
};

struct AutoRegister {
    AutoRegister(const char* name, std::function<void()> body)
    { TestRunner::instance().add(name, std::move(body)); }
};

#define CESL_TEST_CASE_IMPL(name, line)                                  \
    static void cesl_test_fn_##line();                                   \
    static const CESL::test::AutoRegister cesl_test_reg_##line(          \
        name, &cesl_test_fn_##line);                                     \
    static void cesl_test_fn_##line()

#define CESL_TEST_CASE(name) CESL_TEST_CASE_IMPL(name, __LINE__)

} // namespace test
} // namespace CESL

#endif // CESL_TEST_TEST_RUNNER_H_
