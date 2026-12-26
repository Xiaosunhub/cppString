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

// <CESL/Meta/type_traits.h> — type trait shortcuts and detection idiom
#ifndef CESL_META_TYPE_TRAITS_H_
#define CESL_META_TYPE_TRAITS_H_

#include <CESL/Config.h>
#include <type_traits>
#include <utility>

namespace CESL {
namespace meta {

template <class T>
using remove_cvref_t = std::remove_cvref_t<T>;

template <class T>
constexpr bool is_string_like_v =
    std::is_same_v<remove_cvref_t<T>, char*> ||
    std::is_same_v<remove_cvref_t<T>, const char*> ||
    std::is_same_v<remove_cvref_t<T>, std::string> ||
    std::is_same_v<remove_cvref_t<T>, std::string_view>;

template <template <class...> class Trait, class AlwaysVoid, class... Args>
struct is_detected_impl : std::false_type {};

template <template <class...> class Trait, class... Args>
struct is_detected_impl<Trait, std::void_t<Trait<Args...>>, Args...> : std::true_type {};

template <template <class...> class Trait, class... Args>
inline constexpr bool is_detected_v = is_detected_impl<Trait, void, Args...>::value;

template <class T>
using value_type_t = typename remove_cvref_t<T>::value_type;

template <class T>
using iterator_t = decltype(std::begin(std::declval<T&>()));

} // namespace meta
} // namespace CESL

#endif // CESL_META_TYPE_TRAITS_H_
