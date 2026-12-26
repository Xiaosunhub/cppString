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

// <CESL/IO/stream_utils.h> — stream copy, read-all and line iteration helpers
#ifndef CESL_IO_STREAM_UTILS_H_
#define CESL_IO_STREAM_UTILS_H_

#include <CESL/Config.h>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

namespace CESL {
namespace io {

// Copies all bytes from in to out; returns byte count.
inline std::uint64_t copy_stream(std::istream& in, std::ostream& out)
{
    char buffer[8192];
    std::uint64_t total = 0;
    while (in)
    {
        in.read(buffer, sizeof(buffer));
        const std::streamsize n = in.gcount();
        if (n > 0) { out.write(buffer, n); total += static_cast<std::uint64_t>(n); }
    }
    return total;
}

inline std::string read_all(std::istream& in)
{
    std::ostringstream oss;
    copy_stream(in, oss);
    return oss.str();
}

inline std::vector<std::string> read_lines(std::istream& in)
{
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) lines.push_back(line);
    return lines;
}

inline bool write_all(std::ostream& out, const std::string& data)
{
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    return static_cast<bool>(out);
}

} // namespace io
} // namespace CESL

#endif // CESL_IO_STREAM_UTILS_H_
