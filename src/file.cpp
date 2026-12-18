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

#include "file.h"
#include "checksum.h"
#include "method.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif

namespace fs = std::filesystem;

namespace
{
	// std::filesystem::path uses UTF-8 char8_t sources/outputs on every C++20
	// implementation, so non-ASCII paths survive the round trip on Windows.
	fs::path to_path(const CESL::String& value)
	{
		const ::StdString& text = value.s_str();
		return fs::path{ std::u8string_view{
			reinterpret_cast<const char8_t*>(text.data()), text.size() } };
	}

	CESL::String from_path(const fs::path& value)
	{
		const std::u8string text = value.u8string();
		return CESL::String{ ::StdString{
			reinterpret_cast<const char*>(text.data()), text.size() } };
	}

	// Preserve the library's typed exceptions; map everything else coming out
	// of std::filesystem to Invalid_Operation.
	template<class F>
	decltype(auto) guarded(const char* message, F&& fn)
	{
		try
		{
			return fn();
		}
		catch (const CESL::String_Error&)
		{
			throw;
		}
		catch (...)
		{
			throw CESL::Invalid_Operation(message);
		}
	}

	::StdString read_all(const CESL::String& path)
	{
		std::ifstream input{ to_path(path), std::ios::binary };
		if (!input)
			throw CESL::Invalid_Operation("CESL::file: cannot open file for reading");

		::StdString data{ std::istreambuf_iterator<char>{ input }, std::istreambuf_iterator<char>{} };
		if (input.bad())
			throw CESL::Invalid_Operation("CESL::file: read failed");
		return data;
	}

	void write_all(const CESL::String& path, const ::StdString& bytes, bool append)
	{
		const auto mode = std::ios::binary | (append ? std::ios::app : std::ios::trunc);
		std::ofstream output{ to_path(path), mode };
		if (!output)
			throw CESL::Invalid_Operation("CESL::file: cannot open file for writing");

		if (!bytes.empty())
			output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
		output.flush();

		if (!output)
			throw CESL::Invalid_Operation("CESL::file: write failed");
	}
}

namespace CESL
{
	namespace file
	{
		// ---- queries ---------------------------------------------------------

		bool exists(const String& path) noexcept
		{
			try { std::error_code ec; return fs::exists(to_path(path), ec) && !ec; }
			catch (...) { return false; }
		}

		bool is_regular_file(const String& path) noexcept
		{
			try { std::error_code ec; return fs::is_regular_file(to_path(path), ec) && !ec; }
			catch (...) { return false; }
		}

		bool is_directory(const String& path) noexcept
		{
			try { std::error_code ec; return fs::is_directory(to_path(path), ec) && !ec; }
			catch (...) { return false; }
		}

		bool is_empty(const String& path) noexcept
		{
			try { std::error_code ec; return fs::is_empty(to_path(path), ec) && !ec; }
			catch (...) { return false; }
		}

		bool equivalent(const String& lhs, const String& rhs) noexcept
		{
			try { std::error_code ec; return fs::equivalent(to_path(lhs), to_path(rhs), ec) && !ec; }
			catch (...) { return false; }
		}

		bool equals(const String& lhs, const String& rhs)
		{
			return guarded("CESL::file::equals: cannot compare files", [&]() -> bool
				{
					if (CESL::file::size(lhs) != CESL::file::size(rhs))
						return false;

					std::ifstream a{ to_path(lhs), std::ios::binary };
					std::ifstream b{ to_path(rhs), std::ios::binary };
					if (!a || !b)
						throw CESL::Invalid_Operation("CESL::file::equals: cannot open file");

					std::array<char, 65536> left{};
					std::array<char, 65536> right{};

					while (true)
					{
						a.read(left.data(), static_cast<std::streamsize>(left.size()));
						b.read(right.data(), static_cast<std::streamsize>(right.size()));
						const auto na = a.gcount();
						const auto nb = b.gcount();
						if (na != nb)
							return false;
						if (na > 0 && std::memcmp(left.data(), right.data(),
							static_cast<std::size_t>(na)) != 0)
							return false;
						if (na < static_cast<std::streamsize>(left.size()))
							break;
					}

					return true;
				});
		}

		// ---- metadata & path components -------------------------------------

		std::uintmax_t size(const String& path)
		{
			return guarded("CESL::file::size: cannot stat file", [&]() -> std::uintmax_t
				{
					std::error_code ec;
					const auto value = fs::file_size(to_path(path), ec);
					if (ec)
						throw CESL::Invalid_Operation("CESL::file::size: cannot stat file");
					return value;
				});
		}

		std::int64_t last_modified(const String& path)
		{
			return guarded("CESL::file::last_modified: cannot read timestamp", [&]() -> std::int64_t
				{
					std::error_code ec;
					const auto stamp = fs::last_write_time(to_path(path), ec);
					if (ec)
						throw CESL::Invalid_Operation("CESL::file::last_modified: cannot read timestamp");

					// Convert file_clock to system_clock without relying on an
					// implementation-specific epoch offset.
					const auto system_stamp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
						stamp - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
					return static_cast<std::int64_t>(
						std::chrono::duration_cast<std::chrono::seconds>(
							system_stamp.time_since_epoch()).count());
				});
		}

		String size_string(const String& path)
		{
			return CESL::human_size(static_cast<unsigned long long>(CESL::file::size(path)));
		}

		String filename(const String& path)
		{
			return guarded("CESL::file::filename: bad path", [&]() { return from_path(to_path(path).filename()); });
		}

		String stem(const String& path)
		{
			return guarded("CESL::file::stem: bad path", [&]() { return from_path(to_path(path).stem()); });
		}

		String extension(const String& path)
		{
			return guarded("CESL::file::extension: bad path", [&]() { return from_path(to_path(path).extension()); });
		}

		// ---- path resolution / working directory ----------------------------

		String absolute(const String& path)
		{
			return guarded("CESL::file::absolute: cannot resolve path", [&]() { return from_path(fs::absolute(to_path(path))); });
		}

		String canonical(const String& path)
		{
			return guarded("CESL::file::canonical: path does not exist", [&]() { return from_path(fs::canonical(to_path(path))); });
		}

		String weakly_canonical(const String& path)
		{
			return guarded("CESL::file::weakly_canonical: cannot resolve path", [&]() { return from_path(fs::weakly_canonical(to_path(path))); });
		}

		String relative(const String& path, const String& base)
		{
			return guarded("CESL::file::relative: cannot resolve path", [&]() { return from_path(fs::relative(to_path(path), to_path(base))); });
		}

		String current_path()
		{
			return guarded("CESL::file::current_path: cannot query cwd", []() { return from_path(fs::current_path()); });
		}

		void set_current_path(const String& path)
		{
			guarded("CESL::file::set_current_path: cannot change cwd", [&]() { fs::current_path(to_path(path)); });
		}

		String temp_directory()
		{
			return guarded("CESL::file::temp_directory: cannot query temp path", []() { return from_path(fs::temp_directory_path()); });
		}

		String home_directory()
		{
			const char* value = std::getenv("USERPROFILE");
			if (value == nullptr)
				value = std::getenv("HOME");
			return value != nullptr ? String{ ::StdString{ value } } : String{};
		}

		// ---- lifecycle -------------------------------------------------------

		bool create_directory(const String& path) noexcept
		{
			try { return fs::create_directory(to_path(path)); }
			catch (...) { return false; }
		}

		bool create_directories(const String& path) noexcept
		{
			try { return fs::create_directories(to_path(path)); }
			catch (...) { return false; }
		}

		bool remove(const String& path) noexcept
		{
			try { std::error_code ec; return fs::remove(to_path(path), ec) && !ec; }
			catch (...) { return false; }
		}

		std::uintmax_t remove_all(const String& path) noexcept
		{
			try
			{
				std::error_code ec;
				const auto count = fs::remove_all(to_path(path), ec);
				return ec ? 0 : count;
			}
			catch (...) { return 0; }
		}

		bool copy(const String& from, const String& to, bool overwrite) noexcept
		{
			try
			{
				const auto source = to_path(from);
				const auto target = to_path(to);

				// Never let the "overwrite" cleanup delete the source itself.
				std::error_code same;
				if (fs::equivalent(source, target, same) && !same)
					return false;

				if (!fs::exists(source))
					return false;
				if (fs::exists(target))
				{
					if (!overwrite)
						return false;
					std::error_code ec;
					fs::remove_all(target, ec);
					if (ec)
						return false;
				}
				fs::copy(source, target,
					fs::copy_options::recursive | fs::copy_options::overwrite_existing);
				return fs::exists(target);
			}
			catch (...) { return false; }
		}

		bool move(const String& from, const String& to, bool overwrite) noexcept
		{
			try
			{
				const auto source = to_path(from);
				const auto target = to_path(to);

				// Renaming a path onto itself is a no-op; with overwrite=true
				// the old code removed the source before renaming it.
				std::error_code same;
				if (fs::equivalent(source, target, same) && !same)
					return false;

				if (!fs::exists(source))
					return false;
				if (fs::exists(target))
				{
					if (!overwrite)
						return false;
					std::error_code ec;
					fs::remove_all(target, ec);
					if (ec)
						return false;
				}
				std::error_code ec;
				fs::rename(source, target, ec);
				return !ec;
			}
			catch (...) { return false; }
		}

		bool touch(const String& path) noexcept
		{
			try
			{
				const auto target = to_path(path);
				if (fs::exists(target))
				{
					std::error_code ec;
					fs::last_write_time(target, fs::file_time_type::clock::now(), ec);
					return !ec;
				}
				std::ofstream output{ target, std::ios::binary | std::ios::app };
				return output.good();
			}
			catch (...) { return false; }
		}

		void truncate(const String& path, std::uintmax_t new_size)
		{
			guarded("CESL::file::truncate: cannot resize file", [&]()
				{
					std::error_code ec;
					fs::resize_file(to_path(path), new_size, ec);
					if (ec)
						throw CESL::Invalid_Operation("CESL::file::truncate: cannot resize file");
				});
		}

		// ---- content ---------------------------------------------------------

		String read_text(const String& path)
		{
			return String{ read_all(path) };
		}

		void write_text(const String& path, const String& text, bool append)
		{
			write_all(path, text.s_str(), append);
		}

		void append_text(const String& path, const String& text)
		{
			write_text(path, text, true);
		}

		std::vector<String> read_lines(const String& path, bool keep_empty)
		{
			const ::StdString data = read_all(path);
			std::vector<String> lines;
			std::size_t cursor = 0;

			while (cursor < data.size())
			{
				const std::size_t hit = data.find('\n', cursor);
				::StdString line = hit == ::StdString::npos
					? data.substr(cursor)
					: data.substr(cursor, hit - cursor);

				// Only a CR that belongs to a CRLF terminator is stripped. A CR at
				// the end of a final line without a newline is data and must survive.
				if (hit != ::StdString::npos && !line.empty() && line.back() == '\r')
					line.pop_back();
				if (keep_empty || !line.empty())
					lines.push_back(String{ std::move(line) });

				if (hit == ::StdString::npos)
					break;
				cursor = hit + 1;
			}

			return lines;
		}

		void write_lines(const String& path, const std::vector<String>& lines,
			const String& newline)
		{
			const ::StdString separator = newline.s_str();
			::StdString buffer;
			for (const auto& line : lines)
			{
				buffer += line.s_str();
				buffer += separator;
			}
			write_all(path, buffer, false);
		}

		StdString read_bytes(const String& path)
		{
			return read_all(path);
		}

		void write_bytes(const String& path, const StdString& bytes, bool append)
		{
			write_all(path, bytes, append);
		}

		StdString read_chunk(const String& path, std::uintmax_t offset, std::size_t length)
		{
			return guarded("CESL::file::read_chunk: cannot read file", [&]() -> StdString
				{
					std::ifstream input{ to_path(path), std::ios::binary };
					if (!input)
						throw CESL::Invalid_Operation("CESL::file::read_chunk: cannot open file");

					input.seekg(0, std::ios::end);
					const auto end = input.tellg();
					if (end < 0)
						throw CESL::Invalid_Operation("CESL::file::read_chunk: cannot determine file size");
					const auto total = static_cast<std::uintmax_t>(end);
					if (offset > total)
						throw CESL::Index_Out_Of_Range("CESL::file::read_chunk: offset past end of file");

					const auto available = total - offset;
					const std::size_t count = static_cast<std::size_t>(
						std::min<std::uintmax_t>(length, available));
					StdString buffer(count, '\0');
					if (count == 0)
						return buffer;

					input.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
					input.read(buffer.data(), static_cast<std::streamsize>(count));
					buffer.resize(static_cast<std::size_t>(input.gcount()));
					return buffer;
				});
		}

		std::size_t for_each_line(const String& path,
			const std::function<bool(const String&, std::size_t)>& visitor)
		{
			if (!visitor)
				throw CESL::Invalid_Argument("CESL::file::for_each_line: visitor must not be empty");

			const auto lines = read_lines(path, true);
			std::size_t visited = 0;
			for (; visited < lines.size(); ++visited)
			{
				if (!visitor(lines[visited], visited))
				{
					++visited;
					break;
				}
			}
			return visited;
		}

		void write_text_atomic(const String& path, const String& text)
		{
			const String temporary = path + String{ ".tmp" };
			try
			{
				write_all(temporary, text.s_str(), false);
				const auto source = to_path(temporary);
				const auto target = to_path(path);

#ifdef _WIN32
				// std::filesystem::rename cannot replace an existing file on
				// Windows. Deleting the destination first leaves a window where
				// the file is missing, and a failed rename permanently loses the
				// original content. MoveFileExW swaps in one atomic step.
				if (!MoveFileExW(source.c_str(), target.c_str(),
					MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
					throw CESL::Invalid_Operation("CESL::file::write_text_atomic: rename failed");
#else
				std::error_code ec;
				fs::rename(source, target, ec);
				if (ec)
					throw CESL::Invalid_Operation("CESL::file::write_text_atomic: rename failed");
#endif
			}
			catch (...)
			{
				std::error_code ignored;
				fs::remove(to_path(temporary), ignored);
				throw;
			}
		}

		// ---- directory listing ----------------------------------------------

		std::vector<Entry> list(const String& directory, bool recursive)
		{
			return guarded("CESL::file::list: cannot read directory", [&]() -> std::vector<Entry>
				{
					const auto root = to_path(directory);
					if (!fs::is_directory(root))
						throw CESL::Invalid_Operation("CESL::file::list: not a directory");

					std::vector<Entry> entries;
					auto add = [&](const fs::directory_entry& item)
						{
							Entry entry;
							entry.path = from_path(item.path());
							entry.name = from_path(item.path().filename());
							entry.is_directory = item.is_directory();
							entry.is_regular = item.is_regular_file();
							if (entry.is_regular)
								entry.size = item.file_size();
							entries.push_back(std::move(entry));
						};

					if (recursive)
					{
						for (const auto& item : fs::recursive_directory_iterator{ root })
							add(item);
					}
					else
					{
						for (const auto& item : fs::directory_iterator{ root })
							add(item);
					}

					std::sort(entries.begin(), entries.end(),
						[](const Entry& a, const Entry& b) { return a.path.s_str() < b.path.s_str(); });
					return entries;
				});
		}

		std::vector<String> find(const String& directory, const String& extension,
			bool recursive)
		{
			String wanted = extension;
			if (!wanted.empty() && !wanted.startsWith("."))
				wanted = String{ "." } + wanted;

			const auto entries = CESL::file::list(directory, recursive);
			std::vector<String> matches;
			for (const auto& entry : entries)
			{
				if (!entry.is_regular)
					continue;
				if (wanted.empty() || CESL::file::extension(entry.path) == wanted)
					matches.push_back(entry.path);
			}
			return matches;
		}

		// ---- hashing ---------------------------------------------------------

		String hash(const String& path, const String& algorithm)
		{
			const String name = algorithm.copyLower();

			// Validate before touching the filesystem: an unknown algorithm
			// must report Invalid_Argument even when the file does not exist.
			if (name != "md5" && name != "sha256" && name != "crc32"
				&& name != "adler32" && name != "fnv1a64")
				throw CESL::Invalid_Argument("CESL::file::hash: unknown algorithm");

			const String data{ read_bytes(path) };

			if (name == "md5")      return CESL::checksum::md5_hex(data);
			if (name == "sha256")   return CESL::checksum::sha256_hex(data);
			if (name == "crc32")    return CESL::checksum::crc32_hex(data);
			if (name == "adler32")  return CESL::checksum::adler32_hex(data);
			return CESL::checksum::fnv1a64_hex(data);
		}
	}
}
