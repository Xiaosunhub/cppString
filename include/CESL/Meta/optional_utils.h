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

// <CESL/Meta/optional_utils.h> — std::optional helpers: value_or_call, transform, filter
#ifndef CESL_META_OPTIONAL_UTILS_H_
#define CESL_META_OPTIONAL_UTILS_H_

#include <CESL/Config.h>
#include <optional>
#include <utility>

namespace CESL {
namespace meta {

template <class T, class F>
constexpr auto optional_transform(const std::optional<T>& opt, F&& fn)
{
    using R = std::decay_t<std::invoke_result_t<F, const T&>>;
    return opt ? std::optional<R>(std::invoke(std::forward<F>(fn), *opt)) : std::nullopt;
}

template <class T, class F>
constexpr T value_or_call(const std::optional<T>& opt, F&& fallback)
{ return opt ? *opt : std::invoke(std::forward<F>(fallback)); }

template <class T, class Pred>
constexpr std::optional<T> optional_filter(const std::optional<T>& opt, Pred&& pred)
{ return (opt && std::invoke(std::forward<Pred>(pred), *opt)) ? opt : std::nullopt; }

template <class T>
constexpr bool has_value(const std::optional<T>& opt) noexcept { return opt.has_value(); }

} // namespace meta
} // namespace CESL

#endif // CESL_META_OPTIONAL_UTILS_H_
