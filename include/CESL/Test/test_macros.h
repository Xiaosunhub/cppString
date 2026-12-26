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

// <CESL/Test/test_macros.h> — minimal assertion macros for lightweight unit tests
#ifndef CESL_TEST_TEST_MACROS_H_
#define CESL_TEST_TEST_MACROS_H_

#include <CESL/Config.h>
#include <CESL/Test/test_case.h>
#include <iostream>
#include <cstdlib>

namespace CESL {
namespace test {

// Unlike assert(), these macros stay active in release builds.
#define CESL_CHECK(cond, name)                                           \
    do {                                                                 \
        const bool cesl_ok_ = static_cast<bool>(cond);                   \
        CESL::test::TestCase::assertions().push_back(                    \
            CESL::test::Assertion{cesl_ok_, (name), __FILE__, __LINE__}); \
        if (!cesl_ok_) {                                                 \
            ++CESL::test::TestCase::current_failures_ref();              \
            std::cerr << "[CESL_FAIL] " << (name) << " at " << __FILE__  \
                      << ':' << __LINE__ << '\n';                        \
        }                                                                \
    } while (0)

#define CESL_REQUIRE(cond, name)                                         \
    do {                                                                 \
        if (!(cond)) {                                                   \
            std::cerr << "[CESL_FATAL] " << (name) << " at " << __FILE__ \
                      << ':' << __LINE__ << '\n';                        \
            std::abort();                                                \
        }                                                                \
    } while (0)

#define CESL_CHECK_EQ(a, b, name) CESL_CHECK((a) == (b), (name))

} // namespace test
} // namespace CESL

#endif // CESL_TEST_TEST_MACROS_H_
