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

// <CESL/System/environment.h> — environment variable access and platform name
#ifndef CESL_SYSTEM_ENVIRONMENT_H_
#define CESL_SYSTEM_ENVIRONMENT_H_

#include <CESL/Config.h>
#include <CESL/String/cppString.h>
#include <cstdlib>
#include <string>

namespace CESL {
namespace system {

inline bool get_env(const std::string& name, std::string& out)
{
#ifdef _WIN32
    char* buf = nullptr;
    std::size_t size = 0;
    if (_dupenv_s(&buf, &size, name.c_str()) != 0 || !buf) return false;
    out.assign(buf, size);
    std::free(buf);
    return true;
#else
    const char* v = std::getenv(name.c_str());
    if (!v) return false;
    out = v;
    return true;
#endif
}

inline std::string get_env_or(const std::string& name, std::string fallback)
{
    std::string value;
    return get_env(name, value) ? value : std::move(fallback);
}

inline void set_env(const std::string& name, const std::string& value)
{
#ifdef _WIN32
    if (_putenv_s(name.c_str(), value.c_str()) != 0)
#else
    if (::setenv(name.c_str(), value.c_str(), 1) != 0)
#endif
        throw CESL::Invalid_Operation("system: cannot set environment variable");
}

inline void unset_env(const std::string& name)
{
#ifdef _WIN32
    _putenv_s(name.c_str(), "");
#else
    ::unsetenv(name.c_str());
#endif
}

inline const char* platform_name() noexcept { return CESL_OS_NAME; }

} // namespace system
} // namespace CESL

#endif // CESL_SYSTEM_ENVIRONMENT_H_
