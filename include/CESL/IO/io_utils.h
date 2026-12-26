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

// <CESL/IO/io_utils.h> — small IO helpers: read/write whole file and size formatting
#ifndef CESL_IO_IO_UTILS_H_
#define CESL_IO_IO_UTILS_H_

#include <CESL/IO/file.h>
#include <CESL/IO/file_system.h>
#include <fstream>
#include <sstream>
#include <CESL/String/cppString.h>

namespace CESL {
namespace io {

inline std::string read_text_file(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) throw CESL::Invalid_Operation("io: cannot open file for reading");
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

inline void write_text_file(const std::string& path, const std::string& content)
{
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) throw CESL::Invalid_Operation("io: cannot open file for writing");
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    if (!out) throw CESL::Invalid_Operation("io: write failed");
}

inline String format_size(std::uint64_t bytes)
{
    static const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    double value = static_cast<double>(bytes);
    std::size_t unit = 0;
    while (value >= 1024.0 && unit + 1 < 5) { value /= 1024.0; ++unit; }
    std::ostringstream oss;
    oss.setf(std::ios::fixed);
    oss.precision(unit == 0 ? 0 : 1);
    oss << value << ' ' << units[unit];
    return String(oss.str());
}

} // namespace io
} // namespace CESL

#endif // CESL_IO_IO_UTILS_H_
