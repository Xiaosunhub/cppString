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

// <CESL/Data/yaml.h> — lightweight YAML subset parser (mappings, lists, scalars) to json::Value
#ifndef CESL_DATA_YAML_H_
#define CESL_DATA_YAML_H_

#include <CESL/Data/json.h>
#include <vector>
#include <string>
#include <sstream>
#include <CESL/String/cppString.h>

namespace CESL {
namespace data {

// Parses an indentation-based YAML subset (mappings, "- " lists, scalars,
// quoted strings, true/false/null/numbers) into CESL::json::Value.
// Full YAML features (anchors, flow styles, multiline blocks) are not supported.
inline CESL::json::Value parse_yaml(const String& text)
{
    struct Line { std::size_t indent; std::string content; };
    std::vector<Line> lines;
    std::istringstream iss(text.s_str());
    std::string raw;
    while (std::getline(iss, raw))
    {
        std::size_t pos = raw.find_first_not_of(" \t");
        if (pos == std::string::npos || raw[pos] == '#') continue;
        std::string content = raw.substr(pos);
        const std::size_t hash = content.find(" #");
        if (hash != std::string::npos) content.erase(hash);
        lines.push_back(Line{pos, content});
    }
    auto scalar = [](const std::string& s) -> CESL::json::Value {
        if (s == "true") return true;
        if (s == "false") return false;
        if (s == "null" || s == "~") return nullptr;
        if (s.size() >= 2 && ((s.front() == '"' && s.back() == '"') ||
                              (s.front() == '\'' && s.back() == '\'')))
            return CESL::json::Value(s.substr(1, s.size() - 2));
        try { std::size_t idx = 0; double d = std::stod(s, &idx);
              if (idx == s.size()) return CESL::json::Value(d); }
        catch (...) {}
        return CESL::json::Value(s);
    };
    std::size_t at = 0;
    std::function<CESL::json::Value(std::size_t)> parse_block =
        [&](std::size_t base) -> CESL::json::Value {
        if (at >= lines.size() || lines[at].indent < base) return nullptr;
        const bool is_list = lines[at].content.rfind("- ", 0) == 0;
        CESL::json::Value result = is_list
            ? CESL::json::Value(CESL::json::Value::array_t{})
            : CESL::json::Value(CESL::json::Value::object_t{});
        while (at < lines.size() && lines[at].indent == base)
        {
            const std::string& c = lines[at].content;
            if (is_list)
            {
                if (c.rfind("- ", 0) != 0)
                    throw CESL::Invalid_Format("data: mixed YAML sequence/mapping");
                std::string item = c.substr(2);
                const std::size_t colon = item.find(": ");
                if (colon != std::string::npos && colon + 2 < item.size())
                {
                    CESL::json::Value obj(CESL::json::Value::object_t{});
                    obj.object_items().emplace_back(String(item.substr(0, colon)),
                        scalar(item.substr(colon + 2)));
                    ++at;
                    while (at < lines.size() && lines[at].indent > base)
                    {
                        std::string nested = lines[at++].content;
                        const std::size_t k = nested.find(": ");
                        if (k != std::string::npos)
                            obj.object_items().emplace_back(String(nested.substr(0, k)),
                                scalar(nested.substr(k + 2)));
                    }
                    result.array_items().push_back(std::move(obj));
                }
                else { result.array_items().push_back(scalar(item)); ++at; }
            }
            else
            {
                const std::size_t colon = c.find(": ");
                if (colon == std::string::npos)
                    throw CESL::Invalid_Format("data: invalid YAML mapping line");
                const std::string key = c.substr(0, colon);
                const std::string value = c.substr(colon + 2);
                ++at;
                if (value.empty() && at < lines.size() && lines[at].indent > base)
                    result.object_items().emplace_back(String(key), parse_block(lines[at].indent));
                else result.object_items().emplace_back(String(key), scalar(value));
            }
        }
        return result;
    };
    return lines.empty() ? CESL::json::Value(CESL::json::Value::object_t{})
                         : parse_block(lines[0].indent);
}

} // namespace data
} // namespace CESL

#endif // CESL_DATA_YAML_H_
