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

// <CESL/IO/path_utils.h> — path facade with portable normalization helpers
#ifndef CESL_IO_PATH_UTILS_H_
#define CESL_IO_PATH_UTILS_H_

#include <CESL/IO/path.h>
#include <filesystem>
#include <algorithm>

namespace CESL {
namespace io {

namespace fs = std::filesystem;

inline fs::path normalize(const fs::path& path) { return path.lexically_normal(); }
inline fs::path absolute_path(const fs::path& path) { return fs::absolute(path).lexically_normal(); }
inline fs::path parent(const fs::path& path) { return path.parent_path(); }
inline String filename_string(const fs::path& path) { return String(path.filename().string()); }
inline String extension_string(const fs::path& path) { return String(path.extension().string()); }

inline bool has_extension(const fs::path& path, const String& ext)
{
    const String actual = extension_string(path);
    return actual == ext || (ext.size() > 0 && ext[0] == '.' && actual == ext.substr(1));
}

inline fs::path join_path(const fs::path& base, const fs::path& child)
{ return (base / child).lexically_normal(); }

inline bool is_absolute_path(const fs::path& path) noexcept { return path.is_absolute(); }

} // namespace io
} // namespace CESL

#endif // CESL_IO_PATH_UTILS_H_
