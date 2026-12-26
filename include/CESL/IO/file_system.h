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

// <CESL/IO/file_system.h> — file system queries and directory operations
#ifndef CESL_IO_FILE_SYSTEM_H_
#define CESL_IO_FILE_SYSTEM_H_

#include <CESL/Config.h>
#include <CESL/String/cppString.h>
#include <filesystem>
#include <vector>
#include <cstdint>

namespace CESL {
namespace io {

namespace fs = std::filesystem;

inline bool exists(const fs::path& path) noexcept
{ std::error_code ec; return fs::exists(path, ec); }

inline bool is_file(const fs::path& path) noexcept
{ std::error_code ec; return fs::is_regular_file(path, ec); }

inline bool is_directory(const fs::path& path) noexcept
{ std::error_code ec; return fs::is_directory(path, ec); }

inline std::uintmax_t file_size(const fs::path& path)
{
    std::error_code ec;
    const auto n = fs::file_size(path, ec);
    if (ec) throw CESL::Invalid_Operation("io: cannot stat file");
    return n;
}

inline bool create_directories(const fs::path& path)
{
    std::error_code ec;
    const bool created = fs::create_directories(path, ec);
    if (ec) throw CESL::Invalid_Operation("io: cannot create directory");
    return created;
}

inline bool remove(const fs::path& path)
{
    std::error_code ec;
    const bool removed = fs::remove(path, ec);
    if (ec) throw CESL::Invalid_Operation("io: cannot remove path");
    return removed;
}

inline std::vector<fs::path> list_directory(const fs::path& dir)
{
    if (!CESL::io::is_directory(dir))
        throw CESL::Invalid_Argument("io: not a directory");
    std::vector<fs::path> out;
    for (const auto& entry : fs::directory_iterator(dir)) out.push_back(entry.path());
    return out;
}

inline fs::path current_path() { return fs::current_path(); }

} // namespace io
} // namespace CESL

#endif // CESL_IO_FILE_SYSTEM_H_
