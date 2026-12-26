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

// <CESL/Meta/concepts.h> — modern C++ concepts facade reusing Meta/meta.h
#ifndef CESL_META_CONCEPTS_H_
#define CESL_META_CONCEPTS_H_

#include <CESL/Meta/meta.h>
#include <concepts>

namespace CESL {
namespace meta {

using CESL::meta::integral;
using CESL::meta::floating;
using CESL::meta::arithmetic;
using CESL::meta::character;
using CESL::meta::container;
using CESL::meta::callable;
using CESL::meta::signed_integral;
using CESL::meta::unsigned_integral;
using CESL::meta::enumeration;
using CESL::meta::string_like;

template <class T>
concept nullable = requires(T v) { v == nullptr; };

template <class T>
concept iterable = requires(T& v) { std::begin(v); std::end(v); };

template <class T, class U>
concept convertible_both = std::convertible_to<T, U> && std::convertible_to<U, T>;

} // namespace meta
} // namespace CESL

#endif // CESL_META_CONCEPTS_H_
