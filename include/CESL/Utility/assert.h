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

// <CESL/Utility/assert.h> — release-active CESL_ASSERT with custom handler support
#ifndef CESL_UTILITY_ASSERT_H_
#define CESL_UTILITY_ASSERT_H_

#include <CESL/Config.h>
#include <cstdlib>
#include <iostream>
#include <functional>

namespace CESL {
namespace utility {

inline std::function<void(const char*, const char*, int, const char*)>& assert_handler()
{
    static std::function<void(const char*, const char*, int, const char*)> handler =
        [](const char* cond, const char* file, int line, const char* msg) {
            std::cerr << "[CESL_ASSERT] " << file << ':' << line
                      << " (" << cond << ") " << (msg ? msg : "") << '\n';
            std::abort();
        };
    return handler;
}

#define CESL_ASSERT_MSG(cond, msg)                                       \
    do {                                                                 \
        if (!(cond)) {                                                   \
            CESL::utility::assert_handler()(#cond, __FILE__, __LINE__, (msg)); \
        }                                                                \
    } while (0)

#define CESL_ASSERT(cond) CESL_ASSERT_MSG(cond, "")

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_ASSERT_H_
