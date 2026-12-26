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

// <CESL/System/system_utils.h> — build/compiler/endianness information helpers
#ifndef CESL_SYSTEM_SYSTEM_UTILS_H_
#define CESL_SYSTEM_SYSTEM_UTILS_H_

#include <CESL/Config.h>
#include <string>

namespace CESL {
namespace system {

inline const char* compiler_name() noexcept { return CESL_COMPILER_NAME; }
inline const char* operating_system() noexcept { return CESL_OS_NAME; }
inline bool little_endian() noexcept
{
#ifdef CESL_BIG_ENDIAN
    return false;
#else
    return true;
#endif
}
inline std::string build_info()
{ return std::string(CESL_VERSION) + " (" + CESL_COMPILER_NAME + ", " + CESL_OS_NAME + ")"; }

} // namespace system
} // namespace CESL

#endif // CESL_SYSTEM_SYSTEM_UTILS_H_
