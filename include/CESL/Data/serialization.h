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

// <CESL/Data/serialization.h> — generic Serializable concept and key-value serialization helpers
#ifndef CESL_DATA_SERIALIZATION_H_
#define CESL_DATA_SERIALIZATION_H_

#include <CESL/Data/json.h>
#include <sstream>

namespace CESL {
namespace data {

template <class T>
concept JsonSerializable = requires(const T& value) {
    { value.to_json() } -> std::convertible_to<CESL::json::Value>;
};

template <JsonSerializable T>
CESL::json::Value to_json_value(const T& value) { return value.to_json(); }

template <JsonSerializable T>
String to_json_string(const T& value, int indent = -1)
{ return value.to_json().dump(indent); }

inline CESL::json::Value array_of(std::initializer_list<CESL::json::Value> items)
{
    CESL::json::Value out(CESL::json::Value::array_t{});
    for (const auto& item : items) out.array_items().push_back(item);
    return out;
}

inline CESL::json::Value object_of(std::initializer_list<
    std::pair<String, CESL::json::Value>> entries)
{
    CESL::json::Value out(CESL::json::Value::object_t{});
    for (const auto& e : entries) out.object_items().emplace_back(e.first, e.second);
    return out;
}

} // namespace data
} // namespace CESL

#endif // CESL_DATA_SERIALIZATION_H_
