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

// <CESL/Data/json_parser.h> — JSON parser facade reusing CESL/Data/json.h
#ifndef CESL_DATA_JSON_PARSER_H_
#define CESL_DATA_JSON_PARSER_H_

#include <CESL/Data/json.h>
#include <CESL/String/cppString.h>

namespace CESL {
namespace data {

using CESL::json::Value;
using CESL::json::parse;

// Parses a JSON file into a Value; throws on I/O or syntax errors.
inline Value parse_file(const String& path)
{
    std::ifstream in(path.s_str(), std::ios::binary);
    if (!in) throw CESL::Invalid_Operation("data: cannot open JSON file");
    const std::string text((std::istreambuf_iterator<char>(in)),
                           std::istreambuf_iterator<char>());
    return parse(String(text));
}

inline bool try_parse(const String& text, Value& out) noexcept
{
    try { out = parse(text); return true; }
    catch (...) { return false; }
}

} // namespace data
} // namespace CESL

#endif // CESL_DATA_JSON_PARSER_H_
