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

// <CESL/Meta/variant_utils.h> — std::variant visitors, index queries and safe get_if
#ifndef CESL_META_VARIANT_UTILS_H_
#define CESL_META_VARIANT_UTILS_H_

#include <CESL/Config.h>
#include <variant>
#include <type_traits>

namespace CESL {
namespace meta {

template <class T, class... Ts>
constexpr bool holds_alternative_type(const std::variant<Ts...>& v) noexcept
{ return std::holds_alternative<T>(v); }

template <class T, class... Ts>
constexpr const T* get_if_type(const std::variant<Ts...>& v) noexcept
{ return std::get_if<T>(&v); }

template <class... Fs>
constexpr auto overloaded(Fs&&... fs) { return CESL::meta::overload(std::forward<Fs>(fs)...); }

template <class Variant, class... Fs>
constexpr decltype(auto) visit_with(Variant&& v, Fs&&... fs)
{ return std::visit(overloaded(std::forward<Fs>(fs)...), std::forward<Variant>(v)); }

} // namespace meta
} // namespace CESL

#endif // CESL_META_VARIANT_UTILS_H_
