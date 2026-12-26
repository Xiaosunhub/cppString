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

// <CESL/Meta/tuple_utils.h> — tuple for_each / transform / head / tail helpers
#ifndef CESL_META_TUPLE_UTILS_H_
#define CESL_META_TUPLE_UTILS_H_

#include <CESL/Config.h>
#include <tuple>
#include <utility>
#include <type_traits>

namespace CESL {
namespace meta {

// Applies fn to every tuple element in order.
template <class Tuple, class F, std::size_t... I>
constexpr void tuple_for_each_impl(Tuple&& t, F&& fn, std::index_sequence<I...>)
{ (fn(std::get<I>(std::forward<Tuple>(t))), ...); }

template <class Tuple, class F>
constexpr void tuple_for_each(Tuple&& t, F&& fn)
{
    tuple_for_each_impl(std::forward<Tuple>(t), std::forward<F>(fn),
        std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<Tuple>>>{});
}

template <class Tuple, class F, std::size_t... I>
constexpr auto tuple_transform_impl(Tuple&& t, F&& fn, std::index_sequence<I...>)
{ return std::make_tuple(fn(std::get<I>(std::forward<Tuple>(t)))...); }

template <class Tuple, class F>
constexpr auto tuple_transform(Tuple&& t, F&& fn)
{
    return tuple_transform_impl(std::forward<Tuple>(t), std::forward<F>(fn),
        std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<Tuple>>>{});
}

template <class Tuple>
constexpr auto tuple_head(Tuple&& t) { return std::get<0>(std::forward<Tuple>(t)); }

} // namespace meta
} // namespace CESL

#endif // CESL_META_TUPLE_UTILS_H_
