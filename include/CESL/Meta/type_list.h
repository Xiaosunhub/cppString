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

// <CESL/Meta/type_list.h> — compile-time type list facade reusing Meta/meta.h
#ifndef CESL_META_TYPE_LIST_H_
#define CESL_META_TYPE_LIST_H_

#include <CESL/Meta/meta.h>
#include <tuple>

namespace CESL {
namespace meta {

using CESL::meta::type_list;
using CESL::meta::type_at;
using CESL::meta::contains_type;
using CESL::meta::contains_type_v;
using CESL::meta::concat;
using CESL::meta::index_of;
using CESL::meta::index_of_v;
using CESL::meta::type_list_size;

template <class List>
inline constexpr std::size_t type_list_size_v = type_list_size<List>::value;

template <class List, template <class> class Pred>
struct count_types;
template <template <class> class Pred>
struct count_types<type_list<>, Pred> : std::integral_constant<std::size_t, 0> {};
template <class T, class... Ts, template <class> class Pred>
struct count_types<type_list<T, Ts...>, Pred>
    : std::integral_constant<std::size_t,
        (Pred<T>::value ? 1u : 0u) + count_types<type_list<Ts...>, Pred>::value> {};

template <class List, template <class> class Pred>
inline constexpr std::size_t count_types_v = count_types<List, Pred>::value;

} // namespace meta
} // namespace CESL

#endif // CESL_META_TYPE_LIST_H_
