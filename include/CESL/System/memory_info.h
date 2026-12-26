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

// <CESL/System/memory_info.h> — system physical memory queries
#ifndef CESL_SYSTEM_MEMORY_INFO_H_
#define CESL_SYSTEM_MEMORY_INFO_H_

#include <CESL/Config.h>
#include <cstdint>

#ifdef _WIN32
#   include <windows.h>
#else
#   include <unistd.h>
#endif

namespace CESL {
namespace system {

struct MemoryInfo {
    std::uint64_t total_bytes = 0;
    std::uint64_t available_bytes = 0;
    double usage_ratio() const noexcept
    { return total_bytes ? 1.0 - static_cast<double>(available_bytes) /
        static_cast<double>(total_bytes) : 0.0; }
};

inline MemoryInfo query_memory()
{
    MemoryInfo info;
#ifdef _WIN32
    MEMORYSTATUSEX status{};
    status.dwLength = sizeof(status);
    if (GlobalMemoryStatusEx(&status))
    {
        info.total_bytes = status.ullTotalPhys;
        info.available_bytes = status.ullAvailPhys;
    }
#else
    const long pages = sysconf(_SC_PHYS_PAGES);
    const long avail = sysconf(_SC_AVPHYS_PAGES);
    const long page_size = sysconf(_SC_PAGESIZE);
    if (pages > 0 && page_size > 0)
    {
        info.total_bytes = static_cast<std::uint64_t>(pages) * page_size;
        info.available_bytes = static_cast<std::uint64_t>(avail > 0 ? avail : 0) * page_size;
    }
#endif
    return info;
}

} // namespace system
} // namespace CESL

#endif // CESL_SYSTEM_MEMORY_INFO_H_
