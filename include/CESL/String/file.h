// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef CESL_FILE_H_
#define CESL_FILE_H_

#include "cppString.h"
#include <cstdint>
#include <functional>
#include <vector>

namespace CESL
{
	// Filesystem operations built on std::filesystem. Paths are UTF-8 strings.
	// This module is deliberately broader than the small read_file/write_file
	// helpers in method.h (plain text I/O) and load_file/save_file in binary.h
	// (raw byte buffers): it adds metadata, path resolution, directories,
	// lifecycle operations, streaming-friendly reads and file hashing.
	//
	// Query functions never throw. Operations that can fail on the filesystem
	// report failure with a typed CESL::Invalid_Operation (or return false for
	// the bool-returning lifecycle helpers). Bad offsets throw
	// Index_Out_Of_Range and unknown algorithms throw Invalid_Argument.
	namespace file
	{
		// One directory listing item. `path` is the full path, `name` is the
		// final component; sizes are 0 for directories.
		struct CESL_EXPORT Entry
		{
			String path{};
			String name{};
			std::uintmax_t size = 0;
			bool is_directory = false;
			bool is_regular = false;
		};

		// ---- queries (never throw) ------------------------------------------

		bool exists(const String& path) noexcept;
		bool is_regular_file(const String& path) noexcept;
		bool is_directory(const String& path) noexcept;
		bool is_empty(const String& path) noexcept;
		bool equivalent(const String& lhs, const String& rhs) noexcept;
		bool equals(const String& lhs, const String& rhs); // byte compare

		// ---- metadata & path components -------------------------------------

		std::uintmax_t size(const String& path);
		std::int64_t last_modified(const String& path);   // Unix seconds
		String size_string(const String& path);         // e.g. "1.5 KB"
		String filename(const String& path);
		String stem(const String& path);
		String extension(const String& path);           // includes the dot

		// ---- path resolution / working directory ----------------------------

		String absolute(const String& path);
		String canonical(const String& path);           // requires existence
		String weakly_canonical(const String& path);
		String relative(const String& path, const String& base);
		String current_path();
		void set_current_path(const String& path);
		String temp_directory();
		String home_directory();

		// ---- lifecycle (bool = success, never throw) ------------------------

		bool create_directory(const String& path) noexcept;
		bool create_directories(const String& path) noexcept;
		bool remove(const String& path) noexcept;          // files / empty dirs
		std::uintmax_t remove_all(const String& path) noexcept;
		bool copy(const String& from, const String& to, bool overwrite = false) noexcept;
		bool move(const String& from, const String& to, bool overwrite = false) noexcept;
		bool touch(const String& path) noexcept;           // create or bump mtime
		void truncate(const String& path, std::uintmax_t new_size);

		// ---- content --------------------------------------------------------

		String read_text(const String& path);
		void write_text(const String& path, const String& text, bool append = false);
		void append_text(const String& path, const String& text);
		std::vector<String> read_lines(const String& path, bool keep_empty = true);
		void write_lines(const String& path, const std::vector<String>& lines,
			const String& newline = String{ "\n" });

		StdString read_bytes(const String& path);
		void write_bytes(const String& path, const StdString& bytes, bool append = false);
		StdString read_chunk(const String& path, std::uintmax_t offset, std::size_t length);

		// Visit lines in order; the visitor receives (line, zero-based index).
		// Returning false stops early. Returns the number of lines visited.
		std::size_t for_each_line(const String& path,
			const std::function<bool(const String&, std::size_t)>& visitor);

		// Write to a sibling "<path>.tmp", then rename over the destination.
		void write_text_atomic(const String& path, const String& text);

		// ---- directory listing ---------------------------------------------

		// Sorted by path for deterministic results.
		std::vector<Entry> list(const String& directory, bool recursive = false);
		// `extension` may be "txt" or ".txt"; empty matches every file.
		std::vector<String> find(const String& directory,
			const String& extension, bool recursive = true);

		// ---- hashing ---------------------------------------------------------

		// Returns lowercase hex for "md5", "sha256", "crc32", "adler32" and
		// "fnv1a64" (case-insensitive). Unknown names throw Invalid_Argument.
		String hash(const String& path, const String& algorithm);
	}
}

#endif
