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

// <CESL/System/cpu_info.h> — CPU concurrency and vendor string helpers
#ifndef CESL_SYSTEM_CPU_INFO_H_
#define CESL_SYSTEM_CPU_INFO_H_

#include <CESL/Config.h>
#include <thread>
#include <string>

#ifdef _WIN32
#   include <intrin.h>
#endif

namespace CESL {
namespace system {

inline unsigned cpu_concurrency() noexcept
{
    const unsigned n = std::thread::hardware_concurrency();
    return n == 0 ? 1u : n;
}

inline std::string cpu_vendor()
{
#ifdef _WIN32
    int regs[4]{};
    __cpuid(regs, 0);
    std::string vendor;
    for (int i = 1; i <= 3; ++i)
    {
        vendor.push_back(static_cast<char>(regs[i] & 0xFF));
        vendor.push_back(static_cast<char>((regs[i] >> 8) & 0xFF));
        vendor.push_back(static_cast<char>((regs[i] >> 16) & 0xFF));
        vendor.push_back(static_cast<char>((regs[i] >> 24) & 0xFF));
    }
    return vendor;
#else
    return "unknown";
#endif
}

} // namespace system
} // namespace CESL

#endif // CESL_SYSTEM_CPU_INFO_H_
