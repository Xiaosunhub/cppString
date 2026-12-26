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

// <CESL/Meta/meta_utils.h> — misc meta helpers: identity, type_name, index_sequence utils
#ifndef CESL_META_META_UTILS_H_
#define CESL_META_META_UTILS_H_

#include <CESL/Config.h>
#include <type_traits>
#include <string_view>

namespace CESL {
namespace meta {

template <class T>
std::string_view type_name() noexcept
{
#if defined(_MSC_VER)
    return __FUNCSIG__;
#else
    return __PRETTY_FUNCTION__;
#endif
}

template <class T>
struct identity { using type = T; };

template <class T>
using identity_t = typename identity<T>::type;

template <std::size_t... I>
using index_sequence_pair = std::pair<std::index_sequence<I...>, std::index_sequence<I...>>;

using CESL::meta::decay_copy;

} // namespace meta
} // namespace CESL

#endif // CESL_META_META_UTILS_H_
