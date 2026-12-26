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

// <CESL/Utility/env.h> — environment variable facade reusing System/environment.h
#ifndef CESL_UTILITY_ENV_H_
#define CESL_UTILITY_ENV_H_

#include <CESL/System/environment.h>

namespace CESL {
namespace utility {

using CESL::system::get_env;
using CESL::system::get_env_or;
using CESL::system::set_env;
using CESL::system::unset_env;

inline bool is_true_env(const std::string& name)
{
    const std::string v = get_env_or(name, "");
    return v == "1" || v == "true" || v == "TRUE" || v == "on";
}

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_ENV_H_
