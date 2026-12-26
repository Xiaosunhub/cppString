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

// <CESL/Data/data_utils.h> — data helpers: format detection, flattening and key lookup
#ifndef CESL_DATA_DATA_UTILS_H_
#define CESL_DATA_DATA_UTILS_H_

#include <CESL/Data/json.h>
#include <cctype>
#include <vector>

namespace CESL {
namespace data {

enum class DataFormat { Unknown, Json, Csv, Ini, Xml, Yaml };

inline DataFormat detect_format(const String& text)
{
    const std::size_t b = text.find_first_not_of(" \t\r\n");
    if (b == String::npos) return DataFormat::Unknown;
    const char c = text[b];
    if (c == '{' || c == '[') return DataFormat::Json;
    if (c == '<') return DataFormat::Xml;
    const String head = text.substr(b, 64);
    if (head.find("---") == 0) return DataFormat::Yaml;
    if (head.find('=') != String::npos && head.find(',') == String::npos)
        return DataFormat::Ini;
    if (head.find(',') != String::npos) return DataFormat::Csv;
    return DataFormat::Unknown;
}

// Flattens nested objects into "a.b.c" -> scalar entries.
inline void flatten(const CESL::json::Value& value, const String& prefix,
    std::vector<std::pair<String, CESL::json::Value>>& out)
{
    if (value.is_object())
    {
        for (const auto& entry : value.as_object())
        {
            const String path = prefix.empty() ? entry.first : prefix + "." + entry.first;
            flatten(entry.second, path, out);
        }
    }
    else if (value.is_array())
    {
        for (std::size_t i = 0; i < value.size(); ++i)
        {
            const String path = prefix + "[" + String(std::to_string(i)) + "]";
            flatten(value[i], path, out);
        }
    }
    else out.emplace_back(prefix, value);
}

inline std::vector<std::pair<String, CESL::json::Value>> flatten(const CESL::json::Value& value)
{
    std::vector<std::pair<String, CESL::json::Value>> out;
    flatten(value, String(), out);
    return out;
}

} // namespace data
} // namespace CESL

#endif // CESL_DATA_DATA_UTILS_H_
