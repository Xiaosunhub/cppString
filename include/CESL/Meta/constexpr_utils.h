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

// <CESL/Meta/constexpr_utils.h> — constexpr string and numeric helpers
#ifndef CESL_META_CONSTEXPR_UTILS_H_
#define CESL_META_CONSTEXPR_UTILS_H_

#include <CESL/Meta/meta.h>
#include <array>
#include <string_view>

namespace CESL {
namespace meta {

using CESL::meta::fixed_string;
using CESL::meta::clamp_value;
using CESL::meta::pow_int;
using CESL::meta::decay_copy;

template <std::size_t N>
constexpr std::size_t constexpr_strlen(const char (&)[N]) noexcept { return N - 1; }

constexpr bool constexpr_streq(std::string_view a, std::string_view b) noexcept
{ return a == b; }

template <class T>
constexpr T constexpr_min(T a, T b) noexcept { return a < b ? a : b; }

template <class T>
constexpr T constexpr_max(T a, T b) noexcept { return a > b ? a : b; }

template <unsigned N>
constexpr unsigned factorial() noexcept
{ static_assert(N <= 12, "constexpr_utils: factorial overflow"); return N == 0 ? 1 : N * factorial<N - 1>(); }

} // namespace meta
} // namespace CESL

#endif // CESL_META_CONSTEXPR_UTILS_H_
