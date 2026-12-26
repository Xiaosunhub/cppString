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

// <CESL/Meta/reflection.h> — lightweight compile-time struct field reflection (BOOST_DESCRIBE or CESL_CESL_FIELDS)
#ifndef CESL_META_REFLECTION_H_
#define CESL_META_REFLECTION_H_

#include <CESL/Config.h>
#include <tuple>
#include <string_view>

namespace CESL {
namespace meta {

// Opt-in field registration macro:
//   struct Point { int x; int y; CESL_CESL_FIELDS(x, y) };
// Generates a tuple of member pointers and matching field names.
#define CESL_CESL_FIELDS(...)                                            \
    static constexpr auto cesl_fields() { return std::make_tuple(__VA_ARGS__); } \
    static constexpr std::string_view cesl_field_names() {               \
        return CESL_STRINGIFY(__VA_ARGS__);                              \
    }

template <class T>
concept Reflectable = requires { T::cesl_fields(); T::cesl_field_names(); };

template <Reflectable T>
constexpr std::size_t field_count() noexcept
{ return std::tuple_size_v<decltype(T::cesl_fields())>; }

template <Reflectable T, class F>
constexpr void for_each_field(T& obj, F&& fn)
{
    std::apply([&](auto&&... member) { (fn(obj.*member), ...); }, T::cesl_fields());
}

} // namespace meta
} // namespace CESL

#endif // CESL_META_REFLECTION_H_
