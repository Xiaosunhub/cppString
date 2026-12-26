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

// <CESL/System/process.h> — process execution facade reusing CESL::exec plus PID helpers
#ifndef CESL_SYSTEM_PROCESS_H_
#define CESL_SYSTEM_PROCESS_H_

#include <CESL/IO/exec.h>
#include <cstdint>

#ifdef _WIN32
#   include <windows.h>
#else
#   include <unistd.h>
#endif

namespace CESL {
namespace system {

using CESL::exec::Result;
using CESL::exec::Options;
using CESL::exec::run;
using CESL::exec::capture;

inline std::uint32_t current_process_id() noexcept
{
#ifdef _WIN32
    return static_cast<std::uint32_t>(::GetCurrentProcessId());
#else
    return static_cast<std::uint32_t>(::getpid());
#endif
}

// Builds an exec::Result for a command without invoking a shell.
inline Result run_command(const String& command, const Options& options = Options{})
{ return run(command, options); }

} // namespace system
} // namespace CESL

#endif // CESL_SYSTEM_PROCESS_H_
